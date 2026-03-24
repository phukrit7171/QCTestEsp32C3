#include "led_indicator.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "led_indicator";
static led_state_t current_state = LED_STATE_OFF;
static TaskHandle_t blink_task_handle = NULL;

#define LED_INVERTED 1

#if LED_INVERTED
    #define LED_ON  0
    #define LED_OFF 1
#else
    #define LED_ON  1
    #define LED_OFF 0
#endif

static void blink_task(void *param)
{
    bool led_on = false;
    uint32_t delay_ms = 500;

    while (1) {
        if (current_state == LED_STATE_OFF) {
            gpio_set_level(LED_GPIO_NUM, LED_OFF);
            vTaskDelay(pdMS_TO_TICKS(100));
            continue;
        } else if (current_state == LED_STATE_ON) {
            gpio_set_level(LED_GPIO_NUM, LED_ON);
            vTaskDelay(pdMS_TO_TICKS(100));
            continue;
        } else if (current_state == LED_STATE_BLINK_SLOW) {
            delay_ms = 500;
        } else if (current_state == LED_STATE_BLINK_FAST) {
            delay_ms = 125;
        } else if (current_state == LED_STATE_BLINK_ERROR) {
            delay_ms = 250;
        }

        led_on = !led_on;
        gpio_set_level(LED_GPIO_NUM, led_on ? LED_ON : LED_OFF);
        vTaskDelay(pdMS_TO_TICKS(delay_ms));
    }
}

void led_init(void)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << LED_GPIO_NUM),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io_conf);
    gpio_set_level(LED_GPIO_NUM, LED_OFF);

    xTaskCreate(blink_task, "blink_task", 2048, NULL, 3, &blink_task_handle);
    ESP_LOGI(TAG, "LED initialized on GPIO %d (inverted=%d)", LED_GPIO_NUM, LED_INVERTED);
}

void led_set_state(led_state_t state)
{
    current_state = state;
}

led_state_t led_get_state(void)
{
    return current_state;
}
