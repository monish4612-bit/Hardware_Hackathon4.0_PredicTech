<!-- FirmGen source overview v1 -->
# glyph blink

Source-based overview for the generated esp32 firmware. This page records the current source structure and statically identified interfaces. Building the firmware or generating this report does not establish runtime correctness.

Target: `esp32s3`.

Application entry source: `main/entry.c`.

## Modules and runtime entry points

- `app` — app (application, 2 source/header files).
- `bsp` — bsp (board, 2 source/header files).
- `components/firmgen_telemetry` — components/firmgen_telemetry (module, 2 source/header files).
- `components/firmgen_telemetry/include` — components/firmgen_telemetry/include (module, 2 source/header files).
- `configs` — configs (configuration, 4 source/header files).
- `interfaces` — interfaces (module, 1 source/header files).
- `main` — main (entrypoint, 1 source/header files).
- `osal` — osal (abstraction, 1 source/header files).
- `platforms/esp32` — platforms/esp32 (platform, 2 source/header files).
- `utils/helpers` — utils/helpers (utility, 2 source/header files).
- `utils/logger` — utils/logger (utility, 2 source/header files).
- Runtime entry `monitor_task` — fg_proto in `components/firmgen_telemetry/firmgen_proto_monitor.c:588`.
- Runtime entry `telemetry_task` — fg_telemetry in `components/firmgen_telemetry/firmgen_telemetry.c:411`.

## Pins and interfaces found in source

- wifi_manager — `components/firmgen_telemetry/firmgen_proto_monitor.c`.
- mqtt_client — `components/firmgen_telemetry/firmgen_proto_monitor.c`.
- i2c_device — `components/firmgen_telemetry/firmgen_proto_monitor.c`.
- uart_device — `components/firmgen_telemetry/firmgen_proto_monitor.c`.

This is a static inventory, not verified wiring. Check the Firmware Topology panel and board wiring for unresolved connections.

## Build, flash, and documentation

Open this project in FirmGen and select its configured board/toolchain. Use **Build** to compile, **Flash** to program the connected board, and **Monitor** to inspect UART output. Debug/Production telemetry switching rebuilds and reflashes the firmware.

The API report is in `api/html/index.html` beside this overview. Review application behavior on hardware separately. Expand this overview with intended behavior, operating instructions, and validation evidence as these become available.

## Analyzed source inventory

- `CMakeLists.txt`
- `components/firmgen_telemetry/firmgen_proto_monitor.c`
- `components/firmgen_telemetry/firmgen_telemetry.c`
- `components/firmgen_telemetry/include/firmgen_proto_monitor.h`
- `components/firmgen_telemetry/include/firmgen_telemetry.h`
- `firmware/app/app.c`
- `firmware/app/app.h`
- `firmware/bsp/board.c`
- `firmware/bsp/board.h`
- `firmware/configs/app_config.h`
- `firmware/configs/build_config.h`
- `firmware/configs/feature_config.h`
- `firmware/configs/platform_config.h`
- `firmware/interfaces/led_if.h`
- `firmware/osal/osal.h`
- `firmware/platforms/esp32/led_gpio.c`
- `firmware/platforms/esp32/osal_freertos.c`
- `firmware/utils/helpers/helpers.c`
- `firmware/utils/helpers/helpers.h`
- `firmware/utils/logger/logger.c`
- `firmware/utils/logger/logger.h`
- `main/CMakeLists.txt`
- `main/entry.c`
- `main/firmgen_sources.cmake`
- `main/idf_component.yml`
- `sdkconfig`
- `sdkconfig.defaults`
