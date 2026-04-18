# P-ERD SumoBot (ESP32 BLE)

This repository contains the C++ firmware for the **P-ERD SumoBot**, an ESP32-powered combat robot controlled via Bluetooth Low Energy (BLE). It is designed to pair with a custom Flutter mobile app for real-time remote control.

## Features
* **BLE Connectivity:** Fast and low-latency Bluetooth communication.
* **Security Protocol:** Requires a secret password (`P-ERD`) upon connection before unlocking motor controls.
* **Differential Drive:** Full omnidirectional movement including forward, backward, left/right spins, and diagonal arcs.
* **Variable Speed Control:** PWM-based speed adjustments on the fly (0-255).
* **Custom Battle Macros:** Hardcoded evasive and offensive maneuvers:
  * `X` - **Ramming Speed:** Brief reverse followed by a max-speed forward lunge.
  * `D` - **Matador Dodge:** Lightning-fast 90° pivot and reverse to dodge incoming attacks.
  * `1` - **180° Spin:** Quick turnaround maneuver.
  * `C` - **Victory Shimmy:** A celebratory dance sequence.

## Hardware Setup
This code is written for an **ESP32** microcontroller paired with a standard dual-channel motor driver (like the L298N).

### Pin Mapping
| Motor | Function | ESP32 Pin |
| :--- | :--- | :--- |
| **Left** | Forward (IN1) | `GPIO 14` |
| **Left** | Backward (IN2) | `GPIO 27` |
| **Left** | Speed (ENA) | `GPIO 13` |
| **Right**| Forward (IN3) | `GPIO 4` |
| **Right**| Backward (IN4) | `GPIO 16` |
| **Right**| Speed (ENB) | `GPIO 17` |

## BLE Communication Protocol
If you are building your own controller app to interface with this bot, use the following UUIDs and string commands.

* **Service UUID:** `6E400001-B5A3-F393-E0A9-E50E24DCCA9E`
* **RX Characteristic:** `6E400002-B5A3-F393-E0A9-E50E24DCCA9E`

### Command Reference
Upon connecting, the client **must** send the password `P-ERD` to unlock the bot. Once unlocked, it accepts the following string commands:

**Movement:**
* `F` : Forward
* `B` : Backward
* `L` : Spin Left
* `R` : Spin Right
* `FL`, `FR`, `BL`, `BR` : Diagonal movements
* `S` : Standby / Stop motors

**Speed & Macros:**
* `V<0-255>` : Set PWM speed (e.g., `V150` or `V255`)
* `X` : Execute Ram macro
* `D` : Execute Dodge macro
* `1` : Execute 180° Spin macro
* `C` : Execute Dance macro

## Installation
1. Clone or download this repository.
2. Open the `.ino` file in the Arduino IDE.
3. Ensure you have the **ESP32 Board Manager** installed.
4. Select your specific ESP32 board and COM port.
5. Compile and Upload.
