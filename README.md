
---

# Beacon Detection Lab (C Language, WSL/Linux)

## 📌 Overview

This project demonstrates a **simple network beacon simulation and detection mechanism** implemented entirely in **C**.

* A **beacon client** sends constant-sized packets at a fixed interval.
* A **server** monitors incoming traffic and detects beacon behavior based on:

  * Fixed time interval
  * Constant payload size
  * Repetitive communication pattern

This mimics **real-world SOC / NDR beacon detection techniques** used to identify malware command-and-control (C2) activity.

---

## 🧠 Detection Logic

The server raises an alert when it observes:

* The **same source IP**
* Sending packets every **10 seconds (±1 second tolerance)**
* With the **same payload size**
* Repeating this pattern **3 times or more**

Once detected, the server prints a **BEACON ALERT**.

---

## 🧪 Components

### 1️⃣ Beacon Generator (`beacon_generator.c`)

* Sends HTTP POST requests
* Fixed interval: **10 seconds**
* Fixed payload size: **64 bytes**
* Written using **libcurl**

### 2️⃣ Detection Server (`server.c`)

* TCP server listening on port **8080**
* Tracks packet timing and size
* Detects beacon behavior
* Raises alerts to console

---

## 🛠️ Requirements

* Linux / WSL (Ubuntu recommended)
* GCC compiler
* libcurl development library

Install dependencies:

```bash
sudo apt update
sudo apt install gcc libcurl4-openssl-dev
```

---

## ⚙️ Compilation

### Compile Server

```bash
gcc server.c -o server
```

### Compile Beacon

```bash
gcc beacon_generator.c -o beacon -lcurl
```

---

## ▶️ Usage

### Step 1: Start the Detection Server

```bash
./server
```

Expected output:

```
[*] Beacon Detection Server listening on port 8080
```

### Step 2: Run the Beacon

Open another terminal:

```bash
./beacon
```

Expected output:

```
[*] Constant Beacon Started (10s / 64 bytes)
[+] Beacon sent (64 bytes)
```

---

## 🚨 Detection Output Example

After multiple consistent beacons:

```
🚨 BEACON DETECTED 🚨
IP: 127.0.0.1
Interval: 10 seconds
Payload Size: 64 bytes
```

---

## 🔍 What This Simulates

This lab demonstrates indicators commonly used by:

* SOC Analysts
* SIEM Correlation Rules
* Network Detection & Response (NDR)
* EDR Behavioral Analytics

### Indicators Used

| Indicator      | Description              |
| -------------- | ------------------------ |
| Fixed interval | Periodic communication   |
| Constant size  | Automated beacon payload |
| Repetition     | Persistence over time    |
| IP correlation | Same source repeatedly   |

---

## 🚀 Possible Enhancements

* Add jitter and test evasion techniques
* Track multiple clients simultaneously
* Log alerts to a file (SOC-style logs)
* Add payload entropy analysis
* Map detection to **MITRE ATT&CK (T1071 – Application Layer Protocol)**

---

## ⚠️ Disclaimer

This project is for **educational and defensive security research purposes only**.
Do not use this code for unauthorized or malicious activities.

---

## 👨‍💻 Author

Developed as a **Beacon Detection & Analysis Lab** for learning C-based network security and SOC detection logic.

---
