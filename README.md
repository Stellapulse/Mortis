
# Mortis

Mortis is a lightweight process monitoring tool written in C++.  
It can launch a target program as a child process, periodically record its state from `/proc/[pid]/status`, and generate an **obituary report** when the process terminates.

---

## Features
- Forks and executes a target program as a child process.
- Monitors memory usage (`VmRSS`), process state, and thread count every 50 ms.
- Stores snapshots in memory for later inspection.
- Generates a `report.txt` file after the child process exits, including:
  - Executable name and PID
  - Start and end times
  - Last known state before termination
  - Exit code or terminating signal

---

## Build Instructions
- Make sure you have a C++17 compiler and Linux environment (WSL or native Linux).

- bash
 - g++ -std=c++17 -o mortis mortis.cpp
 - This produces the mortis executable.

---

##Usage
- bash
  - ./mortis <working-directory> <executable> [args...]
  - <working-directory>: Directory where the child process should run.

 - <executable>: Path to the program you want to monitor (absolute or relative).

 - [args...]: Arguments passed to the executable.

---


##Examples
- Run a Node.js script inside /home/akarsh/Atlas/src:

- bash
 - ./mortis /home/akarsh/Atlas/src /usr/bin/node index.js
 - Run a local binary in the current directory:

- bash
 - n./mortis . ./myprogram arg1 arg2

---


##Output
- After the child process exits, Mortis writes a report.txt file in the current directory. - - Example contents:

 - ===== Obituary Report =====
  - Executable: /usr/bin/node
  - PID: 12345
  - Started at: Thu Jul  9 10:00:00 2026
  - Ended at: Thu Jul  9 10:05:00 2026
  - ----------------------------
  - Last known state (before death):
    - Timestamp: Thu Jul  9 10:04:59 2026
    - State: S (sleeping)
    - VmRSS: 50 MB
    - Threads: 5
  - ----------------------------
  - Exited normally with code: 0
  - ============================

---


##Notes
- Mortis relies on the Linux /proc filesystem, so it only works on Linux/WSL.

- If you want to monitor scripts, always pass the interpreter (node, python, etc.) as the - executable, followed by the script path.

- Use absolute paths for reliability, especially when running inside WSL.
---

##License
- This project is for educational purposes. Feel free to modify and extend it.

---