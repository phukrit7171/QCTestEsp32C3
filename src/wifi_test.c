#include "wifi_test.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include <stdio.h>

static const char *TAG = "wifi_test";
static wifi_ap_record_t *ap_info;
static uint16_t ap_count = 0;

static void wifi_event_handler(void* arg, esp_event_base_t event_base,
                                int32_t event_id, void* event_data)
{
    if (event_id == WIFI_EVENT_SCAN_DONE) {
        esp_wifi_scan_get_ap_num(&ap_count);
        if (ap_count > 0) {
            ap_info = malloc(sizeof(wifi_ap_record_t) * ap_count);
            esp_wifi_scan_get_ap_records(&ap_count, ap_info);
        }
    }
}

test_result_t wifi_test_run(void)
{
    test_result_t result = {0};

    printf("  Initializing NVS...\n");
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    printf("  Initializing WiFi...\n");

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, WIFI_EVENT_SCAN_DONE, &wifi_event_handler, NULL));

    wifi_scan_config_t scan_config = {
        .ssid = NULL,
        .bssid = NULL,
        .channel = 0,
        .show_hidden = false,
    };

    printf("  Scanning for APs...\n");
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_start());
    ESP_ERROR_CHECK(esp_wifi_scan_start(&scan_config, true));

    vTaskDelay(pdMS_TO_TICKS(2000));

    printf("  Found %d APs\n", ap_count);
    
    if (ap_count > 5) ap_count = 5;
    
    for (int i = 0; i < ap_count; i++) {
        printf("    [%d] %s (RSSI: %d)\n", 
               i + 1, 
               ap_info[i].ssid, 
               ap_info[i].rssi);
    }

    snprintf(result.message, sizeof(result.message), "Found %d APs", ap_count);

    result.passed = (ap_count > 0);

    if (ap_info) {
        free(ap_info);
        ap_info = NULL;
    }

    esp_wifi_stop();
    esp_wifi_deinit();

    return result;
}
