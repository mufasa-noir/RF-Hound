#include "routes.h"
#include "esp_log.h"

const char *TAG = "HTTP-SERVER";
bool mainOptChecker = false;

esp_err_t serverStart(void){
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    httpd_handle_t server = NULL;

    ESP_ERROR_CHECK(httpd_start(&server, &config));

    if (!mainOptChecker){
        if (registerHandler(server, routes, sizeof(routes) / sizeof(routes[0]), "main_menu") == ESP_OK) {
            mainOptChecker = true;
        }
    }
    return ESP_OK;
}

void serverStop(void){
    return ESP_OK;
}