#pragma once
#include "esp_err.h"

esp_err_t radio_wifi_init(void);
esp_err_t server_start(void);

extern bool main_opt_checker;

esp_err_t route_main_menu_register(httpd_handle_t s);
void route_main_menu_deregister(httpd_handle_t s);