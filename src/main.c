#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "driver/uart.h"
#include "led_indicator.h"
#include "test_manager.h"

static const char *TAG = "main";

#define EARLY_LED_GPIO 8

static void early_boot_led(void)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << EARLY_LED_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io_conf);

    for (int i = 0; i < 3; i++) {
        gpio_set_level(EARLY_LED_GPIO, 0);
        vTaskDelay(200 / portTICK_PERIOD_MS);
        gpio_set_level(EARLY_LED_GPIO, 1);
        vTaskDelay(200 / portTICK_PERIOD_MS);
    }
}

void app_main(void)
{
    early_boot_led();

    uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
    };
    uart_param_config(UART_NUM_0, &uart_config);
    uart_set_pin(UART_NUM_0, 20, 21, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    uart_driver_install(UART_NUM_0, 2048, 0, 0, NULL, 0);

    printf("\n========================================\n");
    printf("   ESP32-C3 Test Board v2.0\n");
    printf("   Auto-Test Mode\n");
    printf("========================================\n\n");

    led_init();
    test_manager_init();

    printf("Starting auto-tests...\n\n");

    led_set_state(LED_STATE_BLINK_SLOW);

    test_manager_run_all();

    printf("\n");
    test_manager_print_summary();

    bool all_passed = test_manager_all_passed();

    printf("\n========================================\n");
    if (all_passed) {
        printf("   RESULT: ALL TESTS PASSED\n");
        led_set_state(LED_STATE_BLINK_FAST);
    } else {
        printf("   RESULT: SOME TESTS FAILED\n");
        led_set_state(LED_STATE_BLINK_ERROR);
    }
    printf("========================================\n\n");

    printf("LED Status:\n");
    printf("  Fast Blink = PASS\n");
    printf("  Error Blink = FAIL\n\n");

    ESP_LOGI(TAG, "Tests complete. All passed: %s", all_passed ? "YES" : "NO");

    while (1) {
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}
