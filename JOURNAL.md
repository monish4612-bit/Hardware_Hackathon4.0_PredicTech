# PredicTech Build Journal

## Entry 1 — Designed custom KiCad PCB, 3D enclosure & ESP32-S3 firmware (24.0h)

Designed and built **PredicTech**, a low-cost retrofit predictive maintenance node for industrial machinery.

- **PCB & Schematic:** Designed a custom 2-layer PCB in KiCad integrating the Glyph ESP32-S3 (`GPIO4` for DS18B20), MPU-6050 vibration sensor, ICS-43434 I2S MEMS microphone, current sensor, IR RPM sensor, TB6612FNG motor driver, and TP5100 Li-Ion charger.
- **Enclosure:** Modeled a custom 3D-printed enclosure (`cad/Final 3D Print.step`) to house the PCB, 18650 cell, and sensor connectors.
- **Firmware:** Built modular ESP-IDF acquisition and telemetry firmware to monitor temperature, vibration, acoustics, and current draw in real time.

![Prototype Assembled](images/prototype_assembled.jpg)
![Fabricated PCB](images/pcb_fabricated.jpg)
![CAD Enclosure](images/cad_enclosure.jpg)
