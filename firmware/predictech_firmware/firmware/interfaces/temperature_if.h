/** @file temperature_if.h
 * @brief Startup contract for independent temperature acquisition and serial reporting.
 */
#ifndef TEMPERATURE_IF_H
#define TEMPERATURE_IF_H
#include <stdbool.h>
/** @brief Starts the single temperature acquisition worker.
 * @return True if started or already running; false if task allocation failed.
 * @pre Call from the sole startup task, not an ISR.
 * @note Non-blocking. The worker owns all sensor resources for application lifetime.
 */
bool temperature_start(void);
#endif
