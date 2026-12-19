# Hardware_Hackathon4.0_PredicTech

**PredicTech** — Predictive Maintenance of Industrial Machineries *(Hardware Hackathon 4.0 Submission)*

## Problem Statement
**Track: Retrofit and Revive — 03 Predictive Maintenance for Industrial Machinery**

PCB manufacturing equipment and CNC machines experience unexpected breakdowns due to motor degradation, bearing wear, mechanical misalignment, overheating, and transmission failures. Many existing machines lack built-in condition monitoring, forcing manufacturers to rely on scheduled maintenance or repairs after failure.

**PredicTech** is a low-cost, retrofit predictive maintenance system that monitors vibration, temperature, electrical current, and acoustic signatures to establish normal operating behavior, identify progressive degradation, and provide early maintenance alerts without requiring significant modifications to existing machinery.

## Target Users
- Manufacturing plants & factory floor maintenance teams
- Small-to-medium industrial workshops (MSMEs)
- CNC, motor, pump, and HVAC operators

---

## Hardware & Architecture
- **Microcontroller:** Glyph ESP32-S3 Development Board (`GD004-Glyph-S3`)
- **Sensors:** MPU-6050 (vibration/IMU), Waterproof DS18B20 (temperature on `GPIO4`), G-SENSE ICS-43434 (I2S MEMS microphone), Current Sensor, IR Sensor (RPM)
- **Custom PCB:** Designed in KiCad ([`pcb/`](pcb/))
- **Enclosure:** 3D-printed custom enclosure ([`cad/Final 3D Print.step`](cad/Final%203D%20Print.step))

### Bill of Materials (BOM)
| Component | Quantity | Notes / Pinout |
|---|---|---|
| Glyph ESP32-S3 Development Board (Wi-Fi & BLE with BMS) | 1 | Main microcontroller (`U1`) |
| MPU-6050 Sensor | 1 | 6-axis vibration / accelerometer & gyro |
| Waterproof DS18B20 Temperature Probe | 1 | Machine temperature monitoring (`GPIO4`) |
| G-SENSE ICS-43434 MEMS I2S Microphone | 1 | High-precision acoustic anomaly detection |
| Current Sensor | 1 | Motor current draw monitoring |
| IR Sensor | 1 | RPM / proximity sensing |
| BO Motor (Single Shaft) | 1 | Target test load (`motor1`) |
| TB6612FNG Dual Motor Driver | 1 | Motor driver |
| TP5100 Li-Ion Charging Module | 1 | Battery charging |
| 18650 Li-Ion Rechargeable Cell + Single-Cell Holder | 1 | Portable power supply (`Battery1`) |
| 2.2 kΩ & 10 kΩ Through-Hole Resistors | 1 pack each | Pull-up / biasing (`R1`, `R2`, `R3`) |
| Male Header Pins, Jumper Wires (M-M, M-F, F-F), Hookup Wire, Cable Ties | 1 set | Interconnects & mounting |

### Wiring / Pinout (`GD004-Glyph-S3`)
| Module / Component | Module Pin | Glyph ESP32-S3 (`U1`) Pin | Net / Notes |
|---|---|---|---|
| **Power (`Battery1`)** | `+5V_BATT`, `GND` | `+BATT` (17), `GND` (4, 16) | 5 V / Battery supply; `+3.3V` rail on pins 2, 3 |
| **MPU-6050 (`J1`)** | `VCC` (1), `GND` (2), `SCL` (3), `SDA` (4) | `SCL` (28), `SDA` (27) | I²C bus; powered from `+5V_BATT` & `GND` |
| **DS18B20 (`DS18B20`)** | `VDD` (1), `DATA` (2), `GND` (3) | `D6` (24) | `TEMP_DATA` with `2.2 kΩ` pull-up (`R1`) to `+3.3V` |
| **G-SENSE ICS-43434 (`MIKE1`)** | `VDD` (1), `GND` (2, 3), `WS` (4), `SD` (5), `SCK` (6) | `D8` (22), `D7` (23), `D9` (21) | I²S audio (`I2S_WS`, `SD`, `SCK`) at `3.3V` |
| **Current Sensor (`CurrentSensor1`)** | `GND` (1), `OUT` (2), `VCC` (3) | `D1/BATT_MSR` (26) | `CURR_OUT` via `10 kΩ / 10 kΩ` divider (`R3`, `R2`); `ACS_LOOP1` (`+5V_BATT` → `VM_SENSE`) |
| **IR Sensor (`IRSensor1`)** | `GND` (1), `OUT` (2), `VCC` (3) | `D10` (20) | `IR_RPM` pulse input at `3.3V` |
| **Motor Driver (`GMOD-Motor Driver`)** | `PWMA`, `AIN2`, `AIN1`, `BIN1`, `BIN2`, `PWMB`, `STB` | `D13` (5), `D15` (7), `D14` (6), `D16` (8), `D17` (9), `D18` (10), `D2` (25) | `VCC` → `+3.3V`, `VM` → `VM_SENSE`, `AO1`/`AO2` → `motor1` |

---

## Build & Setup Instructions
1. **PCB Fabrication:** Use [`pcb/GERBER.zip`](pcb/GERBER.zip) for fabrication, or open [`pcb/Hardware hackathon 4.0.kicad_pro`](pcb/Hardware%20hackathon%204.0.kicad_pro) in KiCad.
2. **3D Enclosure:** Print [`cad/Final 3D Print.step`](cad/Final%203D%20Print.step).
3. **Firmware:** Flash the firmware from [`firmware/`](firmware/) onto the ESP32-S3.
4. **Power & Test:** Power the board via the 18650 cell / USB, mount the sensors on the target machinery, and monitor live readings over serial/telemetry.

---

## Project Deliverables
- **CAD (`.STEP`):** [`cad/Final 3D Print.step`](cad/Final%203D%20Print.step)
- **PCB (KiCad Source + Gerbers):** [`pcb/`](pcb/)
- **Firmware Source Code:** [`firmware/`](firmware/)
- **FirmGen Exported Chats:** [`firmgen/`](firmgen/)
- **TinyML (Edge Impulse):** [`tinyml/`](tinyml/)
- **Presentation:** [`docs/presentation.md`](docs/presentation.md)

---

## Project Photos

| Prototype Assembled | Fabricated PCB |
| :---: | :---: |
| ![Prototype Assembled](images/prototype_assembled.jpg) | ![Fabricated PCB](images/pcb_fabricated.jpg) |

| PCB Schematic | 3D-Printed Enclosure (CAD) |
| :---: | :---: |
| ![PCB Schematic](images/pcb_schematic.jpg) | ![3D-Printed Enclosure CAD](images/cad_enclosure.jpg) |

### Team Group Photo

![Team Group Photo](images/team_photo.jpg)

---

## FirmGen

### Exported FirmGen Chats
- [Chat Export 1 — Synchronized Sensor Acquisition](firmgen/chat-5aa3797a-e044-4746-9fc4-e428ceb5afb9.html)
- [Chat Export 2 — Glyph ESP32-S3 Bring-Up & DS18B20](firmgen/chat-c9721a35-ae1a-4a0c-99f0-54be82e30a2d.html)

### FirmGen Task List Screenshots

| Sensor Acquisition Flow | Task List (Synchronized Acquisition) | Task List (DS18B20 Bring-Up) |
| :---: | :---: | :---: |
| ![FirmGen](images/firmgen_screenshot.jpg) | ![FirmGen Task List - Synchronized Acquisition](firmgen/firmgen_tasklist_acquisition.jpg) | ![FirmGen Task List - DS18B20 Bring-Up](firmgen/firmgen_tasklist_ds18b20.jpg) |

---

## TinyML (Edge Impulse)

We trained a TinyML classification and anomaly-detection model in **Edge Impulse** on **46m 9s** of collected sensor data across 4 operating states (`Healthy_3000`, `Idle_3000`, `Imbalance_3000`, `Overload_3000`), producing **7,847** training windows. The **Quantized (int8)** neural network (`66 features → Dense 20 → Dense 10 → 4 classes`, 30 training cycles, LR `0.0005`) achieved **82.3% accuracy** (`0.73` loss, **0.97 ROC AUC**, **0.90** precision, **0.82** recall, **0.80** F1), paired with a **32-cluster** anomaly detection block.

| Data Acquisition (`46m 9s`, 4 Classes) | Feature Generation (`7,847` Training Windows) |
| :---: | :---: |
| ![Edge Impulse Data Acquisition](tinyml/edge_impulse_data_acquisition.jpeg) | ![Edge Impulse Generate Features](tinyml/edge_impulse_features.jpeg) |

| Neural Network Training (`Quantized int8`, `82.3%` Accuracy) | Confusion Matrix & Evaluation Metrics (`0.97` ROC AUC) |
| :---: | :---: |
| ![Edge Impulse Neural Network Training](tinyml/edge_impulse_nn_training.jpeg) | ![Edge Impulse Confusion Matrix](tinyml/edge_impulse_confusion_matrix.jpeg) |

| Anomaly Detection Configuration (`Cluster count: 32`) |
| :---: |
| ![Edge Impulse Anomaly Detection](tinyml/edge_impulse_anomaly_detection.jpeg) |

---

## Demo Video
- **1–2 Min Demo Video:** [Watch on YouTube](https://youtu.be/gssenIf3rQA) | [Watch on Google Drive](https://drive.google.com/file/d/1k4Yt1PODlLcSyhQHA3eqbBt7N3t1y6B5/view?usp=drivesdk) | [View in Repo (`demo/demo_video.mp4`)](demo/demo_video.mp4)

---

## Current Limitations
- **Machine-Specific Calibration:** Thresholds for vibration (MPU-6050), acoustics (ICS-43434), and current draw need baseline calibration for each specific industrial motor or machine.
- **Battery Life & Power:** Currently powered by a single 18650 Li-Ion cell, which is suited for prototyping/short runs; continuous 24/7 factory deployment would require an industrial DC power supply.
- **Industrial Environment & Connectivity:** Wi-Fi/BLE range can be attenuated in heavy metal/RF-noisy factory floors, and the 3D-printed enclosure is not yet IP65-rated for dust/oil.

---

## Team
- **Nambirajan K K**
- **Olimuthu Prakash B**
- **Subash G**
- **Monish S**

