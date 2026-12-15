#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_chip_info.h"
#include "test.h"

#define LED_GPIO GPIO_NUM_4
#define BUTTON_GPIO GPIO_NUM_5 

static const char *TAG = "GPIO_WARMUP";

// static const char *TAG = "rc-car";

void app_main(void)
{
    // Give native USB-Serial-JTAG a moment to enumerate after reset
    vTaskDelay(pdMS_TO_TICKS(5000));

    gpio_config_t led_config = {
        .pin_bit_mask = (1ULL << LED_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&led_config));

    gpio_config_t btn_config = {
        .pin_bit_mask = (1ULL << BUTTON_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&btn_config));

    ESP_LOGI(TAG, "GPIO initialized. Press button on GPIO %d...", BUTTON_GPIO);

    int led_state = 0;

    while(1) {
        int btn_pressed = (gpio_get_level(BUTTON_GPIO) == 0);

        if (btn_pressed) {
            led_state = !led_state;
            gpio_set_level(LED_GPIO, led_state);
            ESP_LOGI(TAG, "Button pressed -> LED is now %s", led_state ? "ON" : "OFF");

            vTaskDelay(pdMS_TO_TICKS(250));
        }

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}
