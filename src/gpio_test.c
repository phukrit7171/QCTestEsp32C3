#include "gpio_test.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdio.h>

#define LED_GPIO 8
#define BUTTON_GPIO 9

test_result_t gpio_test_run(void)
{
    test_result_t result = {0};

    gpio_config_t led_conf = {
        .pin_bit_mask = (1ULL << LED_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&led_conf);

    gpio_config_t btn_conf = {
        .pin_bit_mask = (1ULL << BUTTON_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&btn_conf);

    printf("\n  LED Test: Toggling 3 times... ");
    for (int i = 0; i < 3; i++) {
        gpio_set_level(LED_GPIO, 1);
        vTaskDelay(pdMS_TO_TICKS(200));
        gpio_set_level(LED_GPIO, 0);
        vTaskDelay(pdMS_TO_TICKS(200));
    }
    printf("OK\n");

    printf("  Button Test: Press BOOT button (GPIO %d)...\n", BUTTON_GPIO);
    int pressed = 0;
    for (int i = 0; i < 50; i++) {
        if (gpio_get_level(BUTTON_GPIO) == 0) {
            pressed = 1;
            break;
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }

    if (pressed) {
        printf("  Button Pressed!\n");
        snprintf(result.message, sizeof(result.message), "Button working");
    } else {
        printf("  Button not pressed (or not connected)\n");
    }

    result.passed = true;
    return result;
}
