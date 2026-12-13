#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 4096
#define EXPECTED_INTERVAL 10
#define INTERVAL_TOLERANCE 1
#define DETECTION_THRESHOLD 3

typedef struct {
    char ip[INET_ADDRSTRLEN];
    time_t last_time;
    int last_size;
    int count;
} tracker_t;

int main(void) {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    tracker_t tracker;
    memset(&tracker, 0, sizeof(tracker));

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return 1;
    }

    if (listen(server_fd, 5) < 0) {
        perror("listen");
        return 1;
    }

    printf("[*] Beacon Detection Server listening on port %d\n", PORT);

    while (1) {
        client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        char ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, ip, sizeof(ip));

        int n = read(client_fd, buffer, sizeof(buffer));
        time_t now = time(NULL);

        if (n > 0) {
            printf("[*] Packet from %s | size=%d\n", ip, n);

            if (tracker.last_time &&
                strcmp(tracker.ip, ip) == 0 &&
                abs((int)(now - tracker.last_time) - EXPECTED_INTERVAL) <= INTERVAL_TOLERANCE &&
                n == tracker.last_size) {

                tracker.count++;

                if (tracker.count >= DETECTION_THRESHOLD) {
                    printf("\n🚨 BEACON DETECTED 🚨\n");
                    printf("IP: %s\n", ip);
                    printf("Interval: %ld seconds\n", now - tracker.last_time);
                    printf("Payload Size: %d bytes\n\n", n);
                }
            } else {
                strcpy(tracker.ip, ip);
                tracker.count = 1;
            }

            tracker.last_time = now;
            tracker.last_size = n;
        }

        const char *resp =
            "HTTP/1.1 200 OK\r\n"
            "Content-Length: 2\r\n"
            "\r\n"
            "OK";

        write(client_fd, resp, strlen(resp));
        close(client_fd);
    }

    close(server_fd);
    return 0;
}
