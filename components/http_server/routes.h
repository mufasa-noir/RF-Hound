#pragma once
#include "esp_http_server.h"
#include "esp_err.h"
#include "components.h"

void register_handler(httpd_handle_t server, route_entry_t *routes, size_t route_count, const char *route_name);
void deregister_handler(httpd_handle_t server, route_entry_t *routes, size_t route_count, const char *route_name);
extern const route_entry_t routes[];