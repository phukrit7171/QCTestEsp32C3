#include "test_manager.h"
#include "gpio_test.h"
#include "adc_test.h"
#include "wifi_test.h"
#include "memory_test.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>
#include <stdio.h>

static const char *TAG = "test_manager";

typedef struct {
    const char *name;
    test_result_t (*run)(void);
} test_entry_t;

static test_result_t run_gpio_test(void);
static test_result_t run_adc_test(void);
static test_result_t run_wifi_test(void);
static test_result_t run_memory_test(void);

static test_entry_t tests[TEST_ID_COUNT] = {
    {"GPIO Test", run_gpio_test},
    {"ADC/Temp Test", run_adc_test},
    {"WiFi Test", run_wifi_test},
    {"Memory Test", run_memory_test},
};

static test_result_t results[TEST_ID_COUNT];

void test_manager_init(void)
{
    memset(results, 0, sizeof(results));
    for (int i = 0; i < TEST_ID_COUNT; i++) {
        results[i].passed = false;
        results[i].duration_ms = 0;
        results[i].message[0] = '\0';
    }
    ESP_LOGI(TAG, "Test manager initialized");
}

static test_result_t run_gpio_test(void)
{
    return gpio_test_run();
}

static test_result_t run_adc_test(void)
{
    return adc_test_run();
}

static test_result_t run_wifi_test(void)
{
    return wifi_test_run();
}

static test_result_t run_memory_test(void)
{
    return memory_test_run();
}

void test_manager_run_all(void)
{
    for (int i = 0; i < TEST_ID_COUNT; i++) {
        test_manager_run_single((test_id_t)i);
    }
}

void test_manager_run_single(test_id_t id)
{
    if (id >= TEST_ID_COUNT) {
        return;
    }

    printf("[TEST] %-24s ", tests[id].name);
    fflush(stdout);

    uint32_t start = xTaskGetTickCount() * (1000 / configTICK_RATE_HZ);
    results[id] = tests[id].run();
    uint32_t end = xTaskGetTickCount() * (1000 / configTICK_RATE_HZ);
    results[id].duration_ms = end - start;

    printf("%s (%lums)\n", results[id].passed ? "PASS" : "FAIL", results[id].duration_ms);
    
    if (results[id].message[0] != '\0') {
        printf("      -> %s\n", results[id].message);
    }
}

void test_manager_print_summary(void)
{
    int passed = 0;
    int failed = 0;
    
    printf("=== TEST SUMMARY ===\n");
    printf("%-24s %-8s %-8s\n", "Test Name", "Result", "Duration");
    printf("----------------------------------------\n");
    
    for (int i = 0; i < TEST_ID_COUNT; i++) {
        printf("%-24s %-8s %lums\n", 
               tests[i].name, 
               results[i].passed ? "PASS" : "FAIL",
               results[i].duration_ms);
        
        if (results[i].passed) passed++;
        else failed++;
    }
    
    printf("----------------------------------------\n");
    printf("Total: %d | Passed: %d | Failed: %d\n", TEST_ID_COUNT, passed, failed);
}

void test_manager_clear_results(void)
{
    test_manager_init();
}

bool test_manager_all_passed(void)
{
    for (int i = 0; i < TEST_ID_COUNT; i++) {
        if (!results[i].passed) {
            return false;
        }
    }
    return true;
}

test_result_t test_manager_get_result(test_id_t id)
{
    if (id >= TEST_ID_COUNT) {
        test_result_t empty = {0};
        return empty;
    }
    return results[id];
}
