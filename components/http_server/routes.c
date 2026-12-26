#include <strings.h>
#include "routes.h"

const routeEntry_t routes[] = {
    {routeMainMenuRegister, routeMainMenuDeregister, "main_menu"},
    {routeWifiRegister, routeWifiDeregister, "wifi"},
    {routeBleRegister, routeBleDeregister, "ble"},
};

esp_err_t registerHandler(httpd_handle_t server, routeEntry_t *routes, size_t routeCount, const char *routeName) {
    for (size_t i = 0; i < routeCount; i++){
        if (strcmp(routes[i].routeName, routeName) == 0){
            ESP_ERROR_CHECK(routes[i].registerFunc(server));
            break;
        }  
        if ((i == routeCount - 1) && (strcmp(routes[i].routeName, routeName) != 0)) {
            return ESP_FAIL;
        }
    }
    return ESP_OK;
}
void deregisterHandler(httpd_handle_t server, routeEntry_t *routes, size_t routeCount, const char *routeName) {
    for (size_t i = 0; i < routeCount; i++){
        if (strcmp(routes[i].routeName, routeName) == 0){
            routes[i].deregisterFunc(server);
            break;
        }
    }
}