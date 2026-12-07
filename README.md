# 🚑 ResQPath – Intelligent & Adaptive Traffic Signal for Emergency Vehicle Clearance

## 📌 Project Overview

ResQPath is an IoT-based intelligent traffic signal system designed to prioritize emergency vehicles, especially ambulances, by automatically controlling traffic signals.

The system uses RFID technology to identify authorized emergency vehicles and IR sensors to detect their movement. An ESP32 microcontroller processes the sensor inputs and controls traffic signal LEDs.

The system also integrates the Blynk IoT platform for real-time monitoring and control.

## 🎯 Objectives

- To detect emergency vehicles using RFID technology.
- To provide priority passage for ambulances at traffic intersections.
- To automate traffic signal switching using ESP32.
- To integrate hardware traffic signals with the Blynk IoT platform.
- To restore normal traffic flow after emergency vehicle clearance.
- To reduce emergency response delays caused by traffic congestion.

## ⚙️ Technologies Used

### Hardware Components
- ESP32 Development Board
- RFID Module (RC522)
- RFID Cards
- IR Sensors
- Red, Yellow and Green LEDs
- Resistors
- Breadboard
- Jumper Wires

### Software Components
- Arduino IDE
- Embedded C/C++
- Blynk IoT Platform
- MFRC522 Library
- Blynk Library for ESP32
- Wi-Fi Connectivity

## 🔄 Working Principle

1. The RFID module identifies the authorized emergency vehicle using its RFID card.
2. The ESP32 receives the RFID information.
3. IR sensors detect the vehicle's movement and passage.
4. The controller changes the traffic signal to provide priority clearance.
5. Traffic signal status is communicated to the Blynk IoT platform.
6. After the emergency vehicle passes, the system restores normal traffic operation.

## 🏗️ System Architecture

**Input Section:**
- RFID Module
- IR Sensors

**Processing Section:**
- ESP32 Microcontroller

**Output Section:**
- Traffic Signal LEDs
- Blynk IoT Dashboard

## 📊 Project Results

- Traffic signal LEDs operate correctly on the prototype.
- RFID cards successfully identify emergency vehicles.
- IR sensors detect vehicle passage.
- Automatic traffic signal control is implemented.
- Blynk IoT integration is configured, with further synchronization improvements identified.

## 🚀 Future Enhancements

- Multi-junction traffic signal coordination.
- GPS-based ambulance tracking.
- Cloud-based traffic monitoring.
- Improved sensor calibration and error handling.
- Integration with smart city traffic management systems.

## 👩‍💻 Team Members

1.Jeffy Sansuiya S
2.Jenifer Vincy A
3.Gopika M

**Department:** Electrical and Electronics Engineering

**Institution:** KIT – Kalaignarkarunanidhi Institute of Technology, Coimbatore

**Project Guide:** Dr. M. P. Mohandass

## 📄 Project Documentation

The project presentation is available in the repository as a PDF document.

## 🏷️ Keywords

IoT, ESP32, RFID, IR Sensor, Smart Traffic Management, Emergency Vehicle Detection, Ambulance Priority, Blynk IoT, Intelligent Transportation System.

---

**ResQPath – Saving Time, Saving Lives.** 🚑
