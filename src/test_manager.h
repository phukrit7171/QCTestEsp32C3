#ifndef TEST_MANAGER_H
#define TEST_MANAGER_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    TEST_ID_GPIO,
    TEST_ID_ADC,
    TEST_ID_WIFI,
    TEST_ID_MEMORY,
    TEST_ID_COUNT
} test_id_t;

typedef struct {
    bool passed;
    uint32_t duration_ms;
    char message[128];
} test_result_t;

void test_manager_init(void);
void test_manager_run_all(void);
void test_manager_run_single(test_id_t id);
void test_manager_print_summary(void);
void test_manager_clear_results(void);
bool test_manager_all_passed(void);
test_result_t test_manager_get_result(test_id_t id);

#endif
