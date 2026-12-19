# PredicTech — Predictive Maintenance of Industrial Machineries

> **Hardware Hackathon 4.0** Submission

## Problem Statement
Unplanned downtime in industrial machinery leads to costly production halts, equipment damage, and safety hazards. **PredicTech** provides a low-cost, real-time hardware monitoring node that tracks key machine health parameters (such as temperature and vibration/analog signals) to detect anomalies early and enable predictive maintenance.

## Target Users
- Manufacturing plants & factory floor maintenance teams
- Small-to-medium industrial workshops (MSMEs)
- CNC, motor, pump, and HVAC operators

---

## Hardware & Architecture
- **Microcontroller:** ESP32-S3
- **Sensors:** DS18B20 Temperature Sensor (GPIO4), *[TODO: add any other sensors e.g. accelerometer/current sensor]*
- **Custom PCB:** Designed in KiCad (`pcb/`)
- **Enclosure:** 3D-printed custom enclosure (`cad/Final 3D Print.step`)

### Wiring & Bill of Materials (BOM)
| Component | Quantity | Notes / Pinout |
|---|---|---|
| Glyph ESP32-S3 Development Board (Wi-Fi & BLE with BMS) | 1 | Main microcontroller (U1) |
| MPU-6050 Sensor | 1 | 6-axis vibration / accelerometer & gyro |
| Waterproof DS18B20 Temperature Probe | 1 | Machine temperature monitoring (GPIO4) |
| G-SENSE ICS-43434 MEMS I2S Microphone | 1 | High-precision acoustic anomaly detection |
| Current Sensor | 1 | Motor current draw monitoring |
| IR Sensor | 1 | RPM / proximity sensing |
| BO Motor (Single Shaft) | 1 | Target test load (motor1) |
| TB6612FNG Dual Motor Driver | 1 | Motor driver |
| TP5100 Li-Ion Charging Module | 1 | Battery charging |
| 18650 Li-Ion Rechargeable Cell + Single-Cell Holder | 1 | Portable power supply (Battery1) |
| 2.2 kΩ & 10 kΩ Through-Hole Resistors | 1 pack each | Pull-up / biasing (R1, R2, R3) |
| Male Header Pins, Jumper Wires (M-M, M-F, F-F), Hookup Wire, Cable Ties | 1 set | Interconnects & mounting |
---|---|---|
| ESP32-S3 | 1 | Main controller |
| DS18B20 Temperature Sensor | 1 | Data on `GPIO4` |
| *[TODO: Add remaining components]* | | |

---

## Build & Setup Instructions
1. **PCB Fabrication:** Use [`pcb/GERBER.zip`](pcb/GERBER.zip) for fabrication, or open [`pcb/Hardware hackathon 4.0.kicad_pro`](pcb/Hardware%20hackathon%204.0.kicad_pro) in KiCad.
2. **3D Enclosure:** Print [`cad/Final 3D Print.step`](cad/Final%203D%20Print.step).
3. **Firmware:** Flash the firmware from [`firmware/`](firmware/) onto the ESP32-S3.
4. **Power & Test:** Power the board, mount the sensors on the target machinery, and monitor live readings over serial/telemetry.

---

## Project Deliverables
- **CAD (`.STEP`):** [`cad/Final 3D Print.step`](cad/Final%203D%20Print.step)
- **PCB (KiCad Source + Gerbers):** [`pcb/`](pcb/)
- **Firmware Source Code:** [`firmware/`](firmware/)
- **FirmGen Exported Chats:** [`firmgen/`](firmgen/)

---

## FirmGen Task List & Iteration History
![FirmGen Task List 1](firmgen/tasklist_1.jpg)
![FirmGen Task List 2](firmgen/tasklist_2.jpg)

---

## Project Photos
| Prototype Assembled | PCB Fabricated |
|---|---|
| ![Prototype Assembled](images/prototype_assembled.jpg) | ![PCB Fabricated](images/pcb_fabricated.jpg) |

| PCB Schematic | CAD Enclosure |
|---|---|
| ![PCB Schematic](images/pcb_schematic.jpg) | ![CAD Enclosure](images/cad_enclosure.jpg) |

| FirmGen Screenshot | Team Group Photo |
|---|---|
| ![FirmGen Screenshot](images/firmgen_screenshot.jpg) | *[TODO: Add team group photo link]* |

---

## Demo Video
- **1–2 Min Demo Video:** *[TODO: Paste YouTube / Google Drive link here]*

---

## Current Limitations
- *[TODO: Add 2–3 current limitations, e.g. Wi-Fi range in noisy industrial environments, battery vs. wired power, calibration for specific machine types]*

---

## Team
- **Nambirajan K K**
- **Olimuthu Prakash B**
- **Subash G**
- **Monish S**



