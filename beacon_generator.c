#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define URL "http://127.0.0.1:8080/beacon"
#define INTERVAL 10
#define PAYLOAD_SIZE 64

void send_beacon(void) {
    CURL *curl;
    CURLcode res;

    char payload[PAYLOAD_SIZE + 1];
    memset(payload, 'A', PAYLOAD_SIZE);
    payload[PAYLOAD_SIZE] = '\0';

    curl = curl_easy_init();
    if (!curl) return;

    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, "Content-Type: application/octet-stream");

    curl_easy_setopt(curl, CURLOPT_URL, URL);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payload);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, PAYLOAD_SIZE);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L);

    res = curl_easy_perform(curl);

    if (res == CURLE_OK)
        printf("[+] Beacon sent (%d bytes)\n", PAYLOAD_SIZE);
    else
        printf("[-] Beacon failed\n");

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
}

int main(void) {
    printf("[*] Constant Beacon Started (10s / 64 bytes)\n");

    while (1) {
        send_beacon();
        sleep(INTERVAL);
    }

    return 0;
}
