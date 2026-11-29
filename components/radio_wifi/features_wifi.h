#pragma once
#include "esp_http_server.h"
#include "esp_wifi.h"
#include "esp_log.h"

void *wifi_ap_sta_enum (httpd_handle_t server);
void *wifi_sta_deauth (httpd_handle_t server) ;
void *wifi_pmkid_handshake_capture  (httpd_handle_t server);
void *wifi_captive_portal (httpd_handle_t server);
void *wifi_evil_portal (httpd_handle_t server) ;
void *wifi_24ghz_jamming (httpd_handle_t server) ;
void *wifi_packet_monitoring_injection (httpd_handle_t server);
void *wifi_beacon_flooding (httpd_handle_t server);