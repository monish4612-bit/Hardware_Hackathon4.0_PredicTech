/** @file temperature_ds18b20.c
 * @brief Single-owner DS18B20 acquisition worker using the managed RMT driver.
 * One lifetime task and bus are allocated by SDK/OSAL; temporary discovery handles
 * are released after each search. No application allocation grows with samples.
 */
#include "temperature_if.h"
#include <inttypes.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "app_config.h"
#include "board.h"
#include "osal.h"
#include "ds18b20.h"
#include "onewire_bus.h"
#include "esp_err.h"
#include "esp_log.h"

#define TEMPERATURE_MIN_C (-55.0F)
#define TEMPERATURE_MAX_C (125.0F)
#define DS18B20_FAMILY_CODE (0x28U)
#define ONEWIRE_FAMILY_MASK (0xFFU)

static const char *TAG = "temperature";
static osal_task_t worker_task;

/* Enumerate all ROMs so an ambiguous multi-sensor connection is not silently accepted. */
static esp_err_t temperature_discover(onewire_bus_handle_t bus, ds18b20_device_handle_t *sensor)
{
    onewire_device_iter_handle_t iterator = NULL;
    onewire_device_t selected = {0};
    onewire_device_t device = {0};
    uint32_t sensor_count = 0U;
    esp_err_t error = onewire_new_device_iter(bus, &iterator);
    if (error != ESP_OK)
    {
        return error;
    }
    for (;;)
    {
        error = onewire_device_iter_get_next(iterator, &device);
        if (error != ESP_OK)
        {
            break;
        }
        ESP_LOGI(TAG, "1-Wire ROM=%016" PRIX64, (uint64_t)device.address);
        if ((device.address & ONEWIRE_FAMILY_MASK) == DS18B20_FAMILY_CODE)
        {
            selected = device;
            sensor_count++;
        }
    }
    const esp_err_t cleanup_error = onewire_del_device_iter(iterator);
    if (cleanup_error != ESP_OK)
    {
        ESP_LOGE(TAG, "Iterator release failed: %s", esp_err_to_name(cleanup_error));
        return cleanup_error;
    }
    if (error != ESP_ERR_NOT_FOUND)
    {
        return error;
    }
    if (sensor_count != 1U)
    {
        ESP_LOGW(TAG, "Expected one DS18B20, found %" PRIu32, sensor_count);
        return ESP_ERR_NOT_FOUND;
    }
    /* SDK defines this configuration as an empty struct (GNU C extension). */
    const ds18b20_config_t config = {};
    error = ds18b20_new_device_from_enumeration(&selected, &config, sensor);
    if (error == ESP_OK)
    {
        error = ds18b20_set_resolution(*sensor, DS18B20_RESOLUTION_12B);
    }
    return error;
}

/* Conversion blocks only this task; blink remains owned by the startup task. */
static void temperature_worker(void *argument)
{
    (void)argument;
    onewire_bus_handle_t bus = NULL;
    ds18b20_device_handle_t sensor = NULL;
    uint32_t consecutive_failures = 0U;
    const onewire_bus_config_t bus_config = {
        .bus_gpio_num = BOARD_DS18B20_GPIO,
        .flags.en_pull_up = false
    };
    const onewire_bus_rmt_config_t rmt_config = {
        .max_rx_bytes = APP_ONEWIRE_MAX_RX_BYTES
    };
    ESP_LOGI(TAG, "DS18B20 GPIO%d, external 3.3V power / 2.2kohm pull-up; 12-bit, period=%u ms",
             BOARD_DS18B20_GPIO, (unsigned int)APP_TEMPERATURE_PERIOD_MS);
    for (;;)
    {
        esp_err_t error = ESP_OK;
        if (bus == NULL)
        {
            error = onewire_new_bus_rmt(&bus_config, &rmt_config, &bus);
        }
        if ((error == ESP_OK) && (sensor == NULL))
        {
            error = temperature_discover(bus, &sensor);
        }
        if (error != ESP_OK)
        {
            ESP_LOGW(TAG, "Discovery/configuration failed: %s; retry in %u ms",
                     esp_err_to_name(error), (unsigned int)APP_TEMPERATURE_RETRY_MS);
            if (sensor != NULL)
            {
                const esp_err_t release_error = ds18b20_del_device(sensor);
                if (release_error != ESP_OK)
                {
                    ESP_LOGE(TAG, "Sensor release failed: %s; acquisition halted", esp_err_to_name(release_error));
                    break;
                }
                sensor = NULL;
            }
            osal_delay_ms(APP_TEMPERATURE_RETRY_MS);
            continue;
        }
        const uint32_t started_ms = osal_uptime_ms();
        float temperature_c = NAN;
        error = ds18b20_trigger_temperature_conversion(sensor);
        if (error == ESP_OK)
        {
            error = ds18b20_get_temperature(sensor, &temperature_c);
        }
        if ((error == ESP_OK) && (!isfinite(temperature_c) ||
            (temperature_c < TEMPERATURE_MIN_C) || (temperature_c > TEMPERATURE_MAX_C)))
        {
            error = ESP_ERR_INVALID_RESPONSE;
        }
        if (error == ESP_OK)
        {
            consecutive_failures = 0U;
            ESP_LOGI(TAG, "Temperature: %.2f C", (double)temperature_c);
        }
        else
        {
            consecutive_failures++;
            ESP_LOGW(TAG, "No valid temperature: %s (failure %u/%u)",
                     esp_err_to_name(error), (unsigned int)consecutive_failures,
                     (unsigned int)APP_TEMPERATURE_MAX_FAILURES);
        }
        if (consecutive_failures >= APP_TEMPERATURE_MAX_FAILURES)
        {
            error = ds18b20_del_device(sensor);
            if (error != ESP_OK)
            {
                ESP_LOGE(TAG, "Sensor release failed: %s; acquisition halted", esp_err_to_name(error));
                break;
            }
            sensor = NULL;
            consecutive_failures = 0U;
            osal_delay_ms(APP_TEMPERATURE_RETRY_MS);
            continue;
        }
        /* Unsigned 32-bit elapsed time supports wrap; each acquisition is far below 2^32 ms.
         * If late, skip the missed deadline rather than producing catch-up samples. */
        const uint32_t elapsed_ms = osal_uptime_ms() - started_ms;
        if (elapsed_ms < APP_TEMPERATURE_PERIOD_MS)
        {
            osal_delay_ms(APP_TEMPERATURE_PERIOD_MS - elapsed_ms);
        }
    }
    /* A failed cleanup cannot safely be retried with fresh allocations. Remain halted. */
    for (;;)
    {
        osal_delay_ms(APP_TEMPERATURE_RETRY_MS);
    }
}

bool temperature_start(void)
{
    if (worker_task != NULL)
    {
        return true;
    }
    worker_task = osal_task_create(temperature_worker, "temperature", APP_TEMPERATURE_STACK_BYTES,
                                  NULL, APP_TEMPERATURE_TASK_PRIORITY);
    return worker_task != NULL;
}
