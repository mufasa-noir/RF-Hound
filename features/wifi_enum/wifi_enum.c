#include <strings.h>
#include "esp_wifi.h"
#include "feature_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "esp_timer.h"

#define STACK_SIZE 4096
#define SCAN_STOP BIT0
#define SCAN_START BIT1
#define SCAN_AP_DONE BIT2
#define SCAN_STA_DONE BIT3
#define SCAN_TIMEOUT BIT4

static const char *tag = "Wifi-Enumeration";

EventGroupHandle_t wifiEnumEventGroup;

const feature_t wifiApStaEnum = {
    .name = "wifi enum",
    .start = &wifiEnumStart,
    .stop = &wifiEnumStop,
    .ctx = NULL,
};

void wifiPromiscuousCallback (void *buf, wifi_promiscuous_pkt_type_t type) {
    //Parse the data into a buffer tyo be sent to the web server for front end parsing
}
void wifiEnum (void *arg) {
    wifi_mode_t *mode;
    const wifi_scan_config_t *config;
    bool block;
    wifi_ap_record_t *apList;
    uint16_t apCount;

    ESP_CHECK_ERROR(esp_wifi_get_mode(mode));
    if (!(strcmp(&mode, WIFI_MODE_AP) == 0)) {
        ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
    }
    while (1) {
        if (esp_wifi_scan_start(config, block) == ESP_OK) {
            xEventGroupSetBits(wifiEnumEventGroup, SCAN_AP_DONE);
        }
        EventBits_t bits = xEventGroupGetBits();
        if (bits & SCAN_AP_DONE) {
            if (!strcmp(&mode, WIFI_MODE_STA) == 0) {
                ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
            }
            ESP_ERROR_CHECK(esp_wifi_set_promiscous_rx_cb(wifiPromiscuousCallback));
            ESP_ERROR_CHECK(esp_wifi_set_promiscous_filter(WIFI_PKT_MGMT));
            ESP_ERROR_CHECK(esp_wifi_set_promiscous(true));
            //Check if a certain time limit has been reached then terminate the timer in that case
        }
        bits = xEventGroupGetBits();
        if (bits & SCAN_STOP) {
            ESP_ERROR_CHECK(esp_wifi_set_promiscous(false));
            ESP_ERROR_CHECK(esp_wifi_set_promiscous_rx_cb(NULL));
            ESP_ERROR_CHECK(esp_wifi_set_promiscous_filter(NULL));
            if (!strcmp(&mode, WIFI_MODE_AP) == 0) {
                ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
            }
            break;
        }
    }
    xEventGroupClearBits(wifiEnumEventGroup, SCAN_STOP | SCAN_START | SCAN_AP_DONE | SCAN_STA_DONE);
    xEventGroupSetBits(wifiEnumEventGroup, SCAN_STOP);
    vDeleteTask(NULL);
}

esp_err_t wifiEnumStart(void) {
    wifiEnumEventGroup = xEventGroupCreate();
    TaskHandle_t wifiEnumTask = NULL;

    xEventGroupClearBits(wifiEnumEventGroup, SCAN_STOP | SCAN_START | SCAN_AP_DONE | SCAN_STA_DONE);
    xEventGroupSetBits(wifiEnumEventGroup, SCAN_START);
    xEventGroupWaitBits(wifiEnumEventGroup, SCAN_AP_DONE | SCAN_STA_DONE, pdFALSE, pdTRUE, portMAX_DELAY);
    //Handle the case where the scan has timed out and set the SCAN_STOP bit to terminate the task

    //Handle the case here the user manually stops the scan and set the SCAN STOP bit to terminate the task
    
    xTaskCreate(wifiEnum, "wifi_enum", STACK_SIZE, NULL, 5, &wifiEnumTask);
    return ESP_OK;
}

void wifiEnumStop(void) {

}