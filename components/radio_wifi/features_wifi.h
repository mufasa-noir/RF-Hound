#pragma once
#include "esp_http_server.h"
#include "esp_wifi.h"
#include "esp_log.h"


void *wifiApStaEnum (httpd_handle_t server);
void *wifiStaDeauth (httpd_handle_t server);
void *wifiPmkidHandshakeCapture  (httpd_handle_t server);
void *wifiCaptivePortal (httpd_handle_t server);
void *wifiEvilPortal (httpd_handle_t server) ;
void *wifi24GhzJamming (httpd_handle_t server) ;
void *wifiPacketMonitoringInjection (httpd_handle_t server);
void *wifiBeaconFlooding (httpd_handle_t server);