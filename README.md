# Embedded Finite State Machine (FSM)

This project implements a Finite State Machine (FSM) for an embedded
ARM Cortex-M system using the mbed framework and PlatformIO.

The goal of this project is to demonstrate how structured state-based
design improves clarity, reliability, and fault handling in embedded systems.

---

## System States

The FSM is composed of the following states:

- **INIT**: System initialization and setup  
- **RUN**: Normal system operation  
- **ERROR**: Fault detection state  
- **RESET**: System recovery and logical restart  

State transitions occur automatically based on timing conditions
and system behavior.

---

## Motivation

Finite State Machines are widely used in embedded systems to manage
complex behavior in a deterministic and maintainable way.
This approach avoids deeply nested conditionals and improves
system robustness.

---

## Technologies Used

- C++
- ARM Cortex-M
- mbed framework
- PlatformIO
- CMSIS-DAP / DAPLink

---

## Project Structure

```text
embedded-finite-state-machine/
├── src/
│   └── main.cpp
├── include/
├── lib/
├── test/
├── platformio.ini
├── .gitignore
└── README.md

---

## Build and Upload

1. Open the project in VS Code
2. Build the firmware using PlatformIO
3. Upload the firmware to the target device via CMSIS-DAP

The firmware compiles and uploads successfully to the target hardware.

---

## Validation

Due to the absence of user-accessible I/O peripherals,
system behavior is validated through logical state transitions
and successful firmware execution.

---

## Author

Amanda Moreno
