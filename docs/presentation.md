# PredicTech — Hardware Hackathon 4.0 Presentation

---

## Slide 1: PredicTech
### Predictive Maintenance of Industrial Machineries

**Track:** Retrofit and Revive — 03 Predictive Maintenance for Industrial Machinery

- **Team:** Nambirajan K K, Olimuthu Prakash B, Subash G, Monish S
- **Repository:** [Hardware_Hackathon4.0_PredicTech](https://github.com/monish4612-bit/Hardware_Hackathon4.0_PredicTech)
- **Demo Video:** [Watch on YouTube](https://youtu.be/gssenIf3rQA) | [Watch on Google Drive](https://drive.google.com/file/d/1k4Yt1PODlLcSyhQHA3eqbBt7N3t1y6B5/view?usp=drivesdk) | [View in Repo (`demo/demo_video.mp4`)](../demo/demo_video.mp4)

![Team Group Photo](../images/team_photo.jpg)

---

## Slide 2: Problem Statement & Target Users

### The Problem
- PCB manufacturing equipment and CNC machines suffer unexpected breakdowns from **motor degradation, bearing wear, mechanical misalignment, overheating, and transmission failures**.
- Many legacy machines lack built-in condition monitoring, forcing factories to rely on **scheduled maintenance or reactive post-failure repairs**.

### Our Solution — PredicTech
- A **low-cost, retrofit** predictive maintenance node that monitors **vibration, temperature, electrical current, acoustic signatures, and RPM** to establish normal operating baselines and detect progressive degradation without modifying existing machinery.

### Target Users
- Manufacturing plants & factory floor maintenance teams
- Small-to-medium industrial workshops (MSMEs)
- CNC, motor, pump, and HVAC operators

---

## Slide 3: System Architecture & Hardware

```mermaid
flowchart LR
    MPU["MPU-6050 (Vibration / I2C)"] --> MCU["Glyph ESP32-S3 (GD004)"]
    DS["DS18B20 (Temp / GPIO4)"] --> MCU
    MIC["ICS-43434 (Sound / I2S)"] --> MCU
    CURR["Current Sensor (10k/10k Divider)"] --> MCU
    IR["IR Sensor (RPM / D10)"] --> MCU
    MCU --> DRV["GMOD Motor Driver"]
    DRV --> MOT["BO Motor (Test Load)"]
    BAT["18650 Cell + TP5100 (+5V_BATT)"] --> MCU
```

### Core Components
- **MCU:** Glyph ESP32-S3 (`GD004-Glyph-S3`, Wi-Fi & BLE, 4 MB Flash, 2 MB PSRAM)
- **Sensors:** MPU-6050, Waterproof DS18B20, G-SENSE ICS-43434 I²S Mic, Current Sensor, IR RPM Sensor
- **Actuation / Test Load:** TB6612FNG / GMOD Motor Driver + Single-Shaft BO Motor
- **Power:** 18650 Li-Ion Cell + TP5100 Charging Module

---

## Slide 4: Wiring & Pinout (`GD004-Glyph-S3`)

| Module / Component | Module Pin | Glyph ESP32-S3 (`U1`) Pin | Net / Notes |
|---|---|---|---|
| **Power (`Battery1`)** | `+5V_BATT`, `GND` | `+BATT` (17), `GND` (4, 16) | 5 V / Battery supply; `+3.3V` rail on pins 2, 3 |
| **MPU-6050 (`J1`)** | `VCC` (1), `GND` (2), `SCL` (3), `SDA` (4) | `SCL` (28), `SDA` (27) | I²C bus; powered from `+5V_BATT` & `GND` |
| **DS18B20 (`DS18B20`)** | `VDD` (1), `DATA` (2), `GND` (3) | `D6` (24) / `GPIO4` | `TEMP_DATA` with `2.2 kΩ` pull-up (`R1`) to `+3.3V` |
| **G-SENSE ICS-43434 (`MIKE1`)** | `VDD` (1), `GND` (2, 3), `WS` (4), `SD` (5), `SCK` (6) | `D8` (22), `D7` (23), `D9` (21) | I²S audio (`I2S_WS`, `SD`, `SCK`) at `3.3V` |
| **Current Sensor (`CurrentSensor1`)** | `GND` (1), `OUT` (2), `VCC` (3) | `D1/BATT_MSR` (26) | `CURR_OUT` via `10 kΩ / 10 kΩ` divider (`R3`, `R2`) |
| **IR Sensor (`IRSensor1`)** | `GND` (1), `OUT` (2), `VCC` (3) | `D10` (20) | `IR_RPM` pulse input at `3.3V` |
| **Motor Driver (`GMOD`)** | `PWMA`, `AIN2`, `AIN1`, `BIN1`, `BIN2`, `PWMB`, `STB` | `D13`–`D18`, `D2` (25) | `VCC` → `+3.3V`, `VM` → `VM_SENSE`, `AO1`/`AO2` → `motor1` |

---

## Slide 5: Custom PCB & Schematic (KiCad)

![PCB Schematic](../images/pcb_schematic.jpg)

![Fabricated PCB](../images/pcb_fabricated.jpg)

---

## Slide 6: 3D Enclosure & Assembled Prototype

![3D-Printed Enclosure CAD](../images/cad_enclosure.jpg)

![Prototype Assembled](../images/prototype_assembled.jpg)

---

## Slide 7: TinyML Fault Classification (Edge Impulse)

- **Dataset:** `46m 9s` across 4 classes (`Healthy_3000`, `Idle_3000`, `Imbalance_3000`, `Overload_3000`) → **7,847** training windows.
- **Model:** Quantized `int8` NN (`66 features → Dense 20 → Dense 10 → 4 classes`, 30 cycles, LR `0.0005`).
- **Results:** **82.3% accuracy**, **0.97 ROC AUC**, **0.90** precision, **0.82** recall, **0.80** F1 + **32-cluster** anomaly detection.

![Edge Impulse Confusion Matrix](../tinyml/edge_impulse_confusion_matrix.jpeg)

---

## Slide 8: Current Limitations & Deliverables

### Current Limitations
- **Machine-Specific Calibration:** Thresholds for vibration (MPU-6050), acoustics (ICS-43434), and current draw require baseline calibration per machine.
- **Battery Life & Power:** Single 18650 Li-Ion cell suits prototyping/short runs; 24/7 factory use requires an industrial DC supply.
- **Environment & Enclosure:** Wi-Fi/BLE range can attenuate on RF-noisy factory floors, and the 3D-printed enclosure is not yet IP65-rated.

### Repository Deliverables
- **CAD (`.STEP`):** [`cad/Final 3D Print.step`](../cad/Final%203D%20Print.step)
- **PCB (KiCad + Gerbers):** [`pcb/`](../pcb/) ([`GERBER.zip`](../pcb/GERBER.zip))
- **Firmware:** [`firmware/`](../firmware/)
- **FirmGen Exports & Task Lists:** [`firmgen/`](../firmgen/)
- **TinyML (Edge Impulse):** [`tinyml/`](../tinyml/)
- **Demo Video:** [YouTube](https://youtu.be/gssenIf3rQA) | [Google Drive](https://drive.google.com/file/d/1k4Yt1PODlLcSyhQHA3eqbBt7N3t1y6B5/view?usp=drivesdk) | [`demo/demo_video.mp4`](../demo/demo_video.mp4)
