#pragma once
#include "esp_httpd_server.h"
#include "esp_err.h"

esp_err_t route_ble_register(httpd_handle_t s);
void route_ble_deregister(httpd_handle_t s);

void ble_feature_lookup(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data);

const feature_t *const ble_features[];

const size_t ble_feature_count;
