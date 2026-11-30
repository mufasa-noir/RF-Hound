#include "routes.h"

typedef struct route_entry {
    esp_err_t (*register_func)(httpd_handle_t s);
    void (*deregister_func)(httpd_handle_t s);
    const char *route_name;
}route_entry_t;

const route_entry_t routes[] = {
    {route_main_menu_register, route_main_menu_deregister, "main_menu"},
    {route_wifi_register, route_wifi_deregister, "wifi"},
    {route_ble_register, route_ble_deregister, "ble"},
};

void register_handler(httpd_handle_t server, route_entry_t *routes, size_t route_count, const char *route_name) {
    for (size_t i = 0; i < route_count; i++){
        if (strcmp(routes[i].route_name, route_name) == 0){
            ESP_ERROR_CHECK(routes[i].register_func(server));
            break;
        }   
    }
}
void deregister_handler(httpd_handle_t server, route_entry_t *routes, size_t route_count, const char *route_name) {
    for (size_t i = 0; i < route_count; i++){
        if (strcmp(routes[i].route_name, route_name) == 0){
            routes[i].deregister_func(server);
            break;
        }
    }
}