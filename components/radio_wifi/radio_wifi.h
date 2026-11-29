#pragma once
#include "esp_http_server.h"
#include "esp_err.h"
#inlcude "esp_event.h"

esp_err_t route_wifi_register(httpd_handle_t s);
void route_wifi_deregister(httpd_handle_t s);

void wifi_feature_lookup(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data);

const feature_t *const wifi_features[];

const size_t wifi_feature_count;