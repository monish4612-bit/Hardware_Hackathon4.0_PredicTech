/** @file board.h
 * @brief Declarative Glyph LED mapping from the user-supplied blink sketch.
 * Pin and active-high polarity await visual validation on the board.
 */
#ifndef BOARD_H
#define BOARD_H
#include <stdbool.h>
#include <stdint.h>
#include "app_config.h"
#define BOARD_NAME "Glyph ESP32-S3"
#define BOARD_LED_GPIO APP_LED_GPIO
/* User wiring: external 2.2 kohm pull-up to 3.3 V, externally powered sensor. */
#define BOARD_DS18B20_GPIO APP_DS18B20_GPIO
#define BOARD_LED_ACTIVE_LEVEL (1U)
/** @brief Returns the board identity string; performs no I/O.
 * @return Static, borrowed board name; never NULL.
 */
const char *board_name(void);
/** @brief Converts a logical LED state to its user-specified electrical level.
 * @param[in] on True for illuminated, false for off.
 * @return One for ON, zero for OFF. Does not drive hardware.
 */
static inline uint32_t board_led_level(bool on)
{
    return on ? BOARD_LED_ACTIVE_LEVEL : 0U;
}
#endif
