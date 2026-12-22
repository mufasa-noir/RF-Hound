#pragma once
#include "esp_httpd_server.h"
#include "esp_err.h"

esp_err_t routeBleRegister(httpd_handle_t s);
void routeBleDeregister(httpd_handle_t s);

void bleFeatureLookup(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data);

const featureT *const bleFeatures[];

const size_t bleFeatureCount;
