# Glyph blink bring-up

ESP-IDF firmware for a conventional onboard LED. User-supplied sketch identifies MCU GPIO21 and HIGH=ON; these are user-supplied facts, not the selected DevKitM GPIO48 RGB mapping. Visual validation is pending.

## Behavior

Initialize OFF, immediately command ON, then repeat HIGH/ON for 5000 ms and LOW/OFF for 1000 ms using relative RTOS waits. Scheduler and logging overhead may extend intervals; missed time never produces catch-up bursts. No extra task or application allocation is used. Startup and each successful command are logged. On GPIO failure, stop; a failed runtime write triggers one OFF attempt. OFF cannot be guaranteed if that also fails. Reset restarts the sequence. No motor or sensor peripherals are initialized.

## DS18B20 acquisition

User wiring: DATA to MCU GPIO4 with external 2.2 kohm pull-up to 3.3 V, VDD to 3.3 V and common GND. This is 1-Wire, not I2C despite the board SDA label. GPIO21 blink is unchanged.

The temperature_if contract starts one 4096-byte, priority-1 worker implemented in platforms/esp32/temperature_ds18b20.c. Managed espressif/ds18b20 and onewire_bus components provide RMT timing, ROM enumeration and scratchpad CRC checking. The worker requests 12-bit conversion, then reads Celsius; conversion waits affect only that worker. A one-second cycle includes conversion time; overruns do not catch up. Valid range is -55 to +125 C. Discovery requires exactly one DS18B20 ROM. Errors print no numerical sample. Discovery retries every five seconds; three consecutive acquisition failures release the sensor handle and rediscover. One bus is retained for worker lifetime. Cleanup failure halts acquisition without repeated allocation. SDK driver conversion waiting is used; no independent conversion-completion probe or parasite-power validation has been implemented. External three-wire power is required.

Sensor integration built and flashed to COM18 successfully. A fresh 30-second capture found ROM 43000000D4D63C28 and reported temperatures from 27.88 C to 27.44 C at approximately one-second intervals, with continued blink commands and no detected runtime fault. Evidence: observation:6524404d-3361-4700-a2c8-50f18578e80d. Temperature accuracy and fault recovery experiments remain unverified. Pending checks: live readings, comparison with a trusted thermometer, no-device startup, CRC errors, disconnect/reconnect, multiple sensors, failed allocation and continued blink timing. Host behavior tests remain unexecuted; use Artifacts → Unit Tests.

## Modules

- app/app.c: portable sequence and failure policy.
- interfaces/led_if.h: replaceable single-owner LED contract.
- bsp/board.h: user-supplied mapping and polarity.
- platforms/esp32/led_gpio.c: checked ESP-IDF GPIO access.
- platforms/esp32/osal_freertos.c: existing RTOS delay adapter.
- configs/app_config.h: GPIO and interval configuration.

## Build and deploy

Use Build only or Build, flash & monitor in FirmGen, with this project selected. Console uses the existing ESP-IDF transport (normally 115200 baud). Connect a USB data cable; if enumeration fails, hold BOOT, tap RESET, release BOOT, and retry detection.

## Validation status

Target build and flash to COM18 succeeded. After installing the missing host pyserial dependency, a fresh 20-second monitor capture identified glyph_blink and the final-test startup marker. Command timestamps were ON=292 ms, OFF=5292 ms, ON=6292 ms, OFF=11292 ms, ON=12292 ms: commanded HIGH intervals were 5000 ms and LOW intervals 1000 ms. Evidence: observation:58d2cae4-a102-4417-843d-defad87806a9. Physical LED illumination and host behavior tests remain unverified. Detection reported 4 MB flash and 2 MB PSRAM; PSRAM is not needed by this test. Generated platform telemetry also reports wifi=1; this is not part of the blink application logic. Expected observations: startup marker, alternating commanded ON/HIGH (5000 ms) and OFF/LOW (1000 ms) lines with matching elapsed intervals, and visible matching LED behavior over several cycles and after reset. Logs alone do not prove illumination.

Pending behavioral cases for the actual app with mocked LED and delay seams: successful init followed by ON/wait/OFF/wait; init failure without toggling; runtime write failure with one OFF attempt; OFF recovery failure logged without further retries. Host execution is deferred to Artifacts → Unit Tests.
