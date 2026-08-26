# IoT-Based Real-Time Intravenous Fluid Monitoring & Flow Control System

## Overview

This project presents an **IoT-enabled Intravenous (IV) Fluid Monitoring and Flow Control System** designed to improve patient safety through real-time monitoring, automated flow regulation, and remote healthcare monitoring.

The system monitors **IV fluid level, body temperature, and heart rate** and sends the collected data to the **Blynk IoT platform** through an ESP32. It also provides automated flow control using a motorized rack-and-pinion mechanism.

## Key Features

* Real-time IV fluid-level monitoring
* Non-contact laser-photodiode sensing
* Body temperature monitoring using LM35
* Heart-rate monitoring using a pulse sensor
* Automated IV flow regulation
* Motorized rack-and-pinion mechanism
* ESP32-based Wi-Fi connectivity
* Blynk-based remote monitoring and control
* Real-time alerts for abnormal conditions
* Manual flow-control option

## Hardware Components

* Arduino Uno
* ESP32 Development Board
* HW493 Laser Module
* Photodiode / LDR
* Potentiometer
* LM35 Temperature Sensor
* Heart Rate Pulse Sensor
* Servo Motor
* Rack and Pinion Gear System
* LEDs
* IV Stand
* Mechanical Enclosure

## Software and Platforms

* Arduino IDE
* ESP32
* Blynk IoT Platform
* C/C++ for embedded programming

## Working Principle

### 1. IV Fluid Level Monitoring

A laser beam is directed toward a photodiode/LDR positioned across the IV bag. As the fluid level changes, the received light intensity changes. The sensor output is used to identify low-fluid conditions.

### 2. Patient Vital Monitoring

The **LM35 temperature sensor** measures body temperature, while the **pulse sensor** measures heart rate. The system uses these measurements to identify abnormal conditions such as elevated temperature or abnormal heart rate.

### 3. IV Flow Control

A motorized **rack-and-pinion mechanism** converts rotational motion into linear motion. The rack applies pressure to the IV tube to regulate the fluid flow.

The system provides three flow-control modes:

* High
* Medium
* Low

### 4. IoT Monitoring and Control

The Arduino collects sensor data and communicates with the ESP32. The ESP32 transmits the data to the **Blynk IoT platform** through Wi-Fi.

The Blynk dashboard provides:

* Temperature monitoring
* Heart-rate monitoring
* Fluid-level monitoring
* Flow-control operation
* Remote monitoring
* Alert notifications

## Experimental Results

The prototype was tested by monitoring IV fluid-level changes and patient parameters.

During testing:

* Temperature: approximately **95°F**
* Heart rate: approximately **87 BPM**
* LDR readings changed with the IV fluid level
* The system successfully demonstrated fluid-level monitoring and remote monitoring through the Blynk dashboard

The project report describes higher LDR readings when the IV bag contained more fluid and comparatively lower readings as the fluid level decreased.

## Project Highlights

* Dual-level monitoring of **IV fluid and patient vital signs**
* Low-cost, non-contact fluid-level sensing
* IoT-enabled remote monitoring
* Automated mechanical flow control
* Rack-and-pinion-based flow regulation
* Blynk-based monitoring and control
* Designed with affordability and resource-limited healthcare environments in mind

## Limitations

* Laser-photodiode sensing can be affected by ambient lighting.
* Different IV bag materials may affect sensor readings.
* ESP32-based remote monitoring depends on Wi-Fi connectivity.
* The LM35 and basic pulse sensor may not provide clinical-grade accuracy.
* Further calibration and validation are required for medical applications.

## Future Improvements

* Use higher-accuracy medical-grade sensors
* Improve fluid-level detection under different lighting conditions
* Add accurate real-time flow-rate measurement
* Improve offline operation during network failure
* Develop a custom PCB
* Improve the mechanical enclosure
* Add advanced safety and fail-safe mechanisms
* Improve sensor calibration and reliability

## Project Team

**Bangladesh University of Engineering and Technology (BUET)**
**Department of Electrical and Electronic Engineering**
**EEE 416 — Microprocessor and Embedded Systems Laboratory**

* Mobashira Mehajabin Nomrota
* Mushfiqur Rahman
* Nabanita Sarker
* Nafisa Anjum Promi

## Repository Structure

```text
IoT-IV-Fluid-Monitoring/
│
├── README.md
│
├── Arduino_Code/
│   └── main.ino
│
├── ESP32_Code/
│   └── esp32_blynk.ino
│
├── Circuit/
│   └── circuit_diagram.png
│
├── CAD_Design/
│   ├── IV_Stand/
│   └── Rack_and_Pinion/
│
├── Images/
│   ├── prototype.jpg
│   ├── sensors.jpg
│   └── blynk_dashboard.jpg
│
└── Project_Report/
    └── IV_Fluid_Monitoring_Project_Report.pdf
```

## Project Report

The complete project report is available in the `Project_Report` folder.

## Disclaimer

This project was developed as an **academic prototype** and is not intended for direct clinical use. Further validation, calibration, safety testing, and regulatory approval would be required before deployment in a medical environment.
