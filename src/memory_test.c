#include "memory_test.h"
#include "esp_system.h"
#include "esp_attr.h"
#include "esp_partition.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdio.h>
#include <string.h>

#define RTC_TEST_SIZE 128

static RTC_DATA_ATTR uint8_t rtc_test_data[RTC_TEST_SIZE];

test_result_t memory_test_run(void)
{
    test_result_t result = {0};
    bool all_passed = true;

    printf("  Testing RAM (malloc/free)...\n");
    void *ptr = malloc(1024);
    if (ptr) {
        memset(ptr, 0xAA, 1024);
        free(ptr);
        printf("    RAM test: OK\n");
    } else {
        printf("    RAM test: FAILED\n");
        all_passed = false;
    }

    printf("  Testing RTC memory...\n");
    for (int i = 0; i < RTC_TEST_SIZE; i++) {
        rtc_test_data[i] = (uint8_t)(i & 0xFF);
    }
    
    vTaskDelay(pdMS_TO_TICKS(10));
    
    for (int i = 0; i < RTC_TEST_SIZE; i++) {
        if (rtc_test_data[i] != (uint8_t)(i & 0xFF)) {
            printf("    RTC test: FAILED at offset %d\n", i);
            all_passed = false;
            break;
        }
    }
    
    if (all_passed) {
        printf("    RTC test: OK\n");
    }

    printf("  Testing Flash read...\n");
    const esp_partition_t *part = esp_partition_find_first(
        ESP_PARTITION_TYPE_DATA, 
        ESP_PARTITION_SUBTYPE_DATA_FAT, 
        NULL);
    
    if (part) {
        printf("    Found FAT partition: %lu bytes\n", part->size);
    } else {
        printf("    No FAT partition found (this is OK)\n");
    }

    printf("  Heap info:\n");
    printf("    Free heap: %lu bytes\n", esp_get_free_heap_size());
    printf("    Min free heap: %lu bytes\n", esp_get_minimum_free_heap_size());

    snprintf(result.message, sizeof(result.message), 
             "Heap free: %lu bytes", esp_get_free_heap_size());

    result.passed = all_passed && (esp_get_free_heap_size() > 0);

    return result;
}
