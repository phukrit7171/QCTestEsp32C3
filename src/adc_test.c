#include "adc_test.h"
#include "driver/adc.h"
#include "esp_adc_cal.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdio.h>
#include <math.h>

#define ADC_CHANNEL ADC1_CHANNEL_0

static esp_adc_cal_characteristics_t *adc_chars;

test_result_t adc_test_run(void)
{
    test_result_t result = {0};

    printf("  Initializing ADC...\n");
    
    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(ADC_CHANNEL, ADC_ATTEN_DB_11);

    adc_chars = calloc(1, sizeof(esp_adc_cal_characteristics_t));
    esp_adc_cal_value_t val_type = esp_adc_cal_characterize(ADC_UNIT_1, ADC_ATTEN_DB_11, ADC_WIDTH_BIT_12, 1100, adc_chars);

    if (val_type == ESP_ADC_CAL_VAL_EFUSE_VREF) {
        printf("  eFuse Vref detected\n");
    } else if (val_type == ESP_ADC_CAL_VAL_EFUSE_TP) {
        printf("  eFuse Two Point detected\n");
    } else {
        printf("  Default Vref used\n");
    }

    uint32_t adc_reading = 0;
    for (int i = 0; i < 64; i++) {
        adc_reading += adc1_get_raw(ADC_CHANNEL);
        vTaskDelay(pdMS_TO_TICKS(10));
    }
    adc_reading /= 64;

    uint32_t voltage = esp_adc_cal_raw_to_voltage(adc_reading, adc_chars);
    printf("  Raw ADC: %lu\n", adc_reading);
    printf("  Voltage: %lu mV\n", voltage);

    float temperature = 0;
    #if CONFIG_IDF_TARGET_ESP32C3
    temperature = -10.0 + (float)(voltage - 400) / 12.0;
    #else
    temperature = ((float)voltage - 500.0) / 10.0;
    #endif

    printf("  Temperature: %.1f C\n", temperature);

    snprintf(result.message, sizeof(result.message), "Temp: %.1fC, Vref: %lumV", temperature, voltage);

    result.passed = (voltage > 0 && voltage < 3300);

    free(adc_chars);

    return result;
}
