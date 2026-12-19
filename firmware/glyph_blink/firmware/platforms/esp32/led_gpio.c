/** @file led_gpio.c
 * @brief ESP-IDF adapter exclusively owning the Glyph indicator GPIO.
 */
#include "led_if.h"
#include "board.h"
#include "app_config.h"
#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h"

static const char *TAG = "led_gpio";

bool led_init(void)
{
    const gpio_num_t pin = (gpio_num_t)BOARD_LED_GPIO;
    esp_err_t error = gpio_reset_pin(pin);
    if (error == ESP_OK)
    {
        /* Preload OFF before enabling output to avoid a startup ON pulse. */
        error = gpio_set_level(pin, board_led_level(false));
    }
    if (error == ESP_OK)
    {
        error = gpio_set_direction(pin, GPIO_MODE_OUTPUT);
    }
    if (error != ESP_OK)
    {
        ESP_LOGE(TAG, "LED initialization failed: %s", esp_err_to_name(error));
    }
    return error == ESP_OK;
}

bool led_set(bool on)
{
    const esp_err_t error = gpio_set_level((gpio_num_t)BOARD_LED_GPIO, board_led_level(on));
    if (error != ESP_OK)
    {
        ESP_LOGE(TAG, "LED write failed: %s", esp_err_to_name(error));
    }
    return error == ESP_OK;
}
