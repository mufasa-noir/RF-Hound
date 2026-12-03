#include "esp_err.h"
#include "radio_wifi.h"

static esp_err_t wifi_scan (httpd_req *req) {
    return ESP_OK;
}
static const httpd_uri_t scan = {
    .uri = "/wifi_scan",
    .method = HTTP_GET,
    .handler = wifi_scan,
    .user_ctx = NULL
};
static esp_err_t scan_results (httpd_req *req) {
    return ESP_OK;
}
static const httpd_uri_t results = {
    .uri = "/results",
    .method = HTTP_POST,
    .handler = scan_results,
    .user_ctx = NULL
};

void wifi_scan_register (server) {
    ESP_CHECK_ERROR(httpd_register_uri_handler(server, &wifi_scan));
    ESP_CHECK_ERROR(httpd_register_uri_handler(server, &scan_results));
    ESP_CHECK_ERROR(esp_event_handler_register());
}