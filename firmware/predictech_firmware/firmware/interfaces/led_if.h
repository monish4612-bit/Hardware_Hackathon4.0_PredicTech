/** @file led_if.h
 * @brief Single-owner conventional LED output contract; no SDK types.
 */
#ifndef LED_IF_H
#define LED_IF_H
#include <stdbool.h>
/** @brief Initializes the LED output OFF.
 * @return True on success, false on GPIO failure (logged by the adapter).
 * @note Call once from application task context before led_set(). No waits.
 */
bool led_init(void);
/** @brief Commands the initialized LED output.
 * @param[in] on True for ON, false for OFF.
 * @return True on successful write, false on failure, logged by the adapter.
 * @pre led_init() succeeded; caller owns the LED exclusively.
 * @note Task context only; no waits, allocation or retained arguments.
 */
bool led_set(bool on);
#endif
