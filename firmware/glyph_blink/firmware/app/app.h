/** @file app.h
 * @brief Portable blink application entry contract.
 */
#ifndef APP_H
#define APP_H
/** @brief Initializes OFF then repeats five seconds ON and one second OFF.
 * @note Called once by app_main in task context. Blocks during normal operation.
 * On GPIO failure, attempts OFF and returns without automatic retries.
 */
void app_start(void);
#endif
