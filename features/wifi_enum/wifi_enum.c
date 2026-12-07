#include <strings.h>
#include "esp_wifi.h"
#include "feature_wifi.h"

static const char *TAG = "Wifi-Enumeration";

void wifi_ap_sta_enum(void) {
    wifi_mode_t *mode;
    const wifi_scan_config_t *config;
    bool block;
    ESP_CHECK_ERROR(esp_wifi_get_mode(mode));
    if (!(strcmp(&mode, WIFI_MODE_APSTA) == 0)) {
        ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_APSTA));
    }
    while (1) {
        if (esp_wifi_scan_start(config, block) == ESP_OK) {
    
        }
    }
}