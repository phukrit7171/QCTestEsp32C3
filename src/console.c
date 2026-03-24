#include "console.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "test_manager.h"
#include "led_indicator.h"

#define BUF_SIZE 64
#define PROMPT "Select: "

static void print_menu(void)
{
    printf("\n=== ESP32-C3 Test Board ===\n");
    printf("1. Run All Tests\n");
    printf("2. GPIO Test (LED + Button)\n");
    printf("3. ADC/Temp Test\n");
    printf("4. WiFi Test\n");
    printf("5. Memory Test\n");
    printf("6. Show Results Summary\n");
    printf("7. Reset ESP32\n");
    printf(PROMPT);
    fflush(stdout);
}

static void handle_input(const char *input)
{
    if (strlen(input) == 0) {
        return;
    }

    int choice = input[0] - '0';

    switch (choice) {
        case 1:
            printf("\nRunning All Tests...\n");
            led_set_state(LED_STATE_BLINK_SLOW);
            test_manager_run_all();
            led_set_state(test_manager_all_passed() ? LED_STATE_BLINK_FAST : LED_STATE_BLINK_ERROR);
            break;
        case 2:
            printf("\nRunning GPIO Test...\n");
            led_set_state(LED_STATE_BLINK_SLOW);
            test_manager_run_single(TEST_ID_GPIO);
            led_set_state(test_manager_get_result(TEST_ID_GPIO).passed ? LED_STATE_BLINK_FAST : LED_STATE_BLINK_ERROR);
            break;
        case 3:
            printf("\nRunning ADC/Temp Test...\n");
            led_set_state(LED_STATE_BLINK_SLOW);
            test_manager_run_single(TEST_ID_ADC);
            led_set_state(test_manager_get_result(TEST_ID_ADC).passed ? LED_STATE_BLINK_FAST : LED_STATE_BLINK_ERROR);
            break;
        case 4:
            printf("\nRunning WiFi Test...\n");
            led_set_state(LED_STATE_BLINK_SLOW);
            test_manager_run_single(TEST_ID_WIFI);
            led_set_state(test_manager_get_result(TEST_ID_WIFI).passed ? LED_STATE_BLINK_FAST : LED_STATE_BLINK_ERROR);
            break;
        case 5:
            printf("\nRunning Memory Test...\n");
            led_set_state(LED_STATE_BLINK_SLOW);
            test_manager_run_single(TEST_ID_MEMORY);
            led_set_state(test_manager_get_result(TEST_ID_MEMORY).passed ? LED_STATE_BLINK_FAST : LED_STATE_BLINK_ERROR);
            break;
        case 6:
            printf("\n");
            test_manager_print_summary();
            break;
        case 7:
            printf("\nResetting ESP32...\n");
            vTaskDelay(pdMS_TO_TICKS(100));
            esp_restart();
            break;
        default:
            printf("\nInvalid option. Try 1-7.\n");
            break;
    }
}

void console_task(void *param)
{
    char input_buffer[BUF_SIZE];
    int input_pos = 0;

    printf("\n\n");
    printf("**************************************\n");
    printf("*     ESP32-C3 Test Board v1.2       *\n");
    printf("**************************************\n");

    print_menu();

    while (1) {
        int c = getchar();
        
        if (c == EOF) {
            vTaskDelay(pdMS_TO_TICKS(100));
            continue;
        }

        if (c == '\r' || c == '\n') {
            printf("\n");
            input_buffer[input_pos] = '\0';
            handle_input(input_buffer);
            input_pos = 0;
            print_menu();
        } else if (c == 127 || c == 8) {
            if (input_pos > 0) {
                input_pos--;
                printf("\b \b");
            }
        } else if (c >= 32 && c <= 126) {
            if (input_pos < BUF_SIZE - 1) {
                input_buffer[input_pos++] = c;
                printf("%c", c);
            }
        }
        fflush(stdout);
    }
}
