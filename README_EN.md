# Pick and Place Robot with BLE Control 🤖🏎️

An ESP32-based mobile line-follower and articulated Pick and Place robotic system, designed for autonomous navigation and object manipulation using servo motors with real-time wireless telemetry.

✅ **Project Status:** Functional / Completed

This project has achieved full system integration: autonomous track navigation using infrared sensors, automated pick-and-place routines, and a web-based control/telemetry dashboard powered by Bluetooth Low Energy (BLE).

## Technologies Used

![ESP32](https://img.shields.io/badge/ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino-00979D?style=for-the-badge&logo=Arduino&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![HTML5](https://img.shields.io/badge/HTML5-E34F26?style=for-the-badge&logo=html5&logoColor=white)
![JavaScript](https://img.shields.io/badge/JavaScript-F7DF1E?style=for-the-badge&logo=javascript&logoColor=black)
![Robotics](https://img.shields.io/badge/Robotics-555555?style=for-the-badge)
![Embedded Systems](https://img.shields.io/badge/Embedded_Systems-FF9800?style=for-the-badge)

---

## Project Overview

The objective of this project is to develop a low-cost robotic Pick and Place system capable of autonomously navigating a track and manipulating small objects through multiple servo motors controlled by an ESP32 microcontroller.

The robot combines embedded systems, electronics, mechanical design, and state-of-the-art wireless communication, applying practical industrial automation concepts through the Web Bluetooth API to bypass heavy native mobile applications.

---

## Current Features

* **Autonomous Navigation:** Line-following system powered by a 5-IR sensor array with path-correction algorithms for smooth curves and sharp pivot turns.
* **Automated Stations:** Cross-line detection for automatic stopping and triggering of robotic arm routines.
* **Robotic Arm:** 4-DOF mechanism driven by servo motors for precise picking and placing tasks.
* **BLE Telemetry & Control:** Real-time optimized WebApp that receives sensor status every 50ms and allows manual command overrides (`R` Pick, `D` Place, `P` Stop).
* **Modular Structure:** Custom chassis and brackets tailored for clean electronics housing and power distribution.

---

## Hardware Components

* ESP32 Development Board (NodeMCU / DevKit V1).
* 4 Servo Motors (Base, Arm, Forearm, Gripper).
* 2 DC Motors with gearboxes + L298N Dual H-Bridge Driver.
* 5-Channel Infrared Sensor Array (TCRT5000).
* Power management module (Battery Pack / External regulated power supply).
* Structural chassis and connection wiring.

---

## Repository Structure

```text
pick-and-place-robot/
│
├── code/
│   ├── esp32/          <-- ESP32 .ino Firmware source code
│   └── mobile-app/     <-- Control Web Interface (app pap.html)
│
├── docs/
│   ├── paper.pdf       <-- Project's theoretical documentation
│   ├── diagrams/       <-- ESP32 Pinout and wiring schematics
│   └── datasheets/     <-- Component datasheets (ESP32, SG90, etc.)
│
├── images/
│   ├── prototype/
│   ├── electronics/
│   └── assembly/
│
├── videos/             <-- Working demonstrations
│
└── README.md
```

---

## Development Roadmap

* ✅ Initial mechanical design and assembly.
* ✅ Programming of the line-following logic on the ESP32.
* ✅ Control system migration to BLE WebApp (HTML5/JS via Chrome browser).
* ✅ Functional testing of real-time IR sensor telemetry.
* ✅ Synchronization of automatic robotic arm routines.
* ✅ Repository finalization and technical documentation

---

## Applications

* Industrial Automation & Mechatronics.
* Mobile Robotics & Kinematic Manipulators.
* Embedded Systems & Internet of Things (IoT).
* Web User Interface Development (Web Bluetooth API)

---

## Authors

* Martin Alloatti
* Alan Benelli

Developed as a university project focused on robotics, embedded systems, automation, and electronics.
