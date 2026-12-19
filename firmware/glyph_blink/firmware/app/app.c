/** @file app.c
 * @brief Blink policy, single owner of the indicator through the LED interface.
 */
#include "app.h"
#include <stdbool.h>
#include <stdint.h>
#include "app_config.h"
#include "led_if.h"
#include "temperature_if.h"
#include "osal.h"
#include "logger.h"

static const char *TAG = "app";

void app_start(void)
{
    bool is_on = true;
    if (!temperature_start())
    {
        ESP_LOGE(TAG, "Temperature worker could not start; blink remains available");
    }
    if (!led_init())
    {
        ESP_LOGE(TAG, "Blink stopped: LED initialization failed");
        return;
    }
    ESP_LOGI(TAG, "Glyph ESP32-S3 final blink test started");
    ESP_LOGI(TAG, "Timing: HIGH=%u ms, LOW=%u ms; visual LED check required",
             (unsigned int)APP_LED_HIGH_TIME_MS, (unsigned int)APP_LED_LOW_TIME_MS);
    for (;;)
    {
        if (!led_set(is_on))
        {
            if (!led_set(false))
            {
                ESP_LOGE(TAG, "Could not establish LED OFF after write failure");
            }
            ESP_LOGE(TAG, "Blink stopped: LED write failed");
            return;
        }
        const uint32_t hold_time_ms = is_on ? APP_LED_HIGH_TIME_MS : APP_LED_LOW_TIME_MS;
        ESP_LOGI(TAG, "LED %s commanded; holding for %u ms",
                 is_on ? "ON / HIGH" : "OFF / LOW", (unsigned int)hold_time_ms);
        /* Relative waits avoid catch-up bursts after scheduler delays. */
        osal_delay_ms(hold_time_ms);
        is_on = !is_on;
    }
}
