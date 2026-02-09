# macOS Login & Process Anomaly Detection System

## Overview
A host-based security monitoring system built on macOS using C++ that detects
login activity and suspicious running processes. The project simulates basic
Endpoint Detection and Response (EDR) behavior using macOS unified logs and
process inspection.

## Features
- Real-time login event monitoring using Apple Unified Logs
- Detection of suspicious processes running from uncommon directories
- Anomaly detection for unusual login times
- Color-coded terminal output for quick severity identification
- Lightweight and dependency-free

## Technologies Used
- C++
- macOS Unified Logging (`log stream`)
- Process inspection (`ps aux`)
- clang++ (LLVM toolchain)
- Git & GitHub

## How It Works
1. Login events are captured from macOS unified logs
2. Running processes are scanned for suspicious execution paths
3. Anomalies are flagged and logged in real time
4. Alerts are written to a local log file for analysis

## Compilation
```bash
clang++ login_monitor.cpp -std=c++17 -o login_monitor
clang++ process_monitor.cpp -std=c++17 -o process_monitor
clang++ anomaly_engine.cpp -std=c++17 -o anomaly_engine

sudo ./login_monitor
sudo ./process_monitor
./anomaly_engine

