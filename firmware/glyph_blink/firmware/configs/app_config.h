/** @file app_config.h
 * @brief Blink configuration; GPIO21 follows the user's Glyph sketch.
 */
#ifndef APP_CONFIG_H
#define APP_CONFIG_H
#define APP_LED_GPIO (21)
#define APP_LED_HIGH_TIME_MS (5000U)
#define APP_LED_LOW_TIME_MS (1000U)
#define APP_DS18B20_GPIO (4)
#define APP_TEMPERATURE_PERIOD_MS (1000U)
#define APP_TEMPERATURE_RETRY_MS (5000U)
#define APP_TEMPERATURE_MAX_FAILURES (3U)
#define APP_TEMPERATURE_STACK_BYTES (4096U)
#define APP_TEMPERATURE_TASK_PRIORITY (1U)
#define APP_ONEWIRE_MAX_RX_BYTES (10U)
#endif
