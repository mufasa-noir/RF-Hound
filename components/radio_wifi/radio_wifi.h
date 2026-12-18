#pragma once
#include "esp_http_server.h"
#include "esp_err.h"
#inlcude "esp_event.h"

esp_err_t routeWifiRegister(httpd_handle_t s);
void routeWifiDeregister(httpd_handle_t s);

void wifiFeatureLookup(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data);

const featureT *const wifiFeatures[];

const size_t wifiFeatureCount;