#pragma once
#include "esp_http_server.h"
#include "esp_err.h"
#include "components.h"

typedef struct routeEntry {
    esp_err_t (*registerFunc)(httpd_handle_t s);
    void (*deregisterFunc)(httpd_handle_t s);
    const char *routeName;
} routeEntry_t;

esp_err_t registerHandler(httpd_handle_t server, routeEntry_t *routes, size_t routeCount, const char *routeName);
void deregisterHandler(httpd_handle_t server, routeEntry_t *routes, size_t routeCount, const char *routeName);
extern const routeEntry_t routes[];