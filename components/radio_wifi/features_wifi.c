#include "feature.h"
#include "radio_wifi.h"

const featureCategory_t gCategoryWifi = {
    .name = "wifi",
    .enter = wifiStart,
    .exit = wifiStop,
};

const feature_t *const wifiFeatures[] = {
    &wifiApStaEnum,
    &wifiStaDeauth,
    &wifiPmkidHandshakeCapture,
    &wifiCaptivePortal,
    &wifiEvilPortal,
    &wifi24GhzJamming,
    &wifiPacketMonitoringInjection,
    &wifiBeaconFlooding
};

const size_t wifiFeatureCount = sizeof(wifiFeatures) / sizeof(wifiFeatures[0]);

void wifiFeatureLookup(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data) {
    const char *name = (const char *)event_data;
    for (size_t i = 0; i < wifiFeatureCount; i++) {
        if (strcmp(wifiFeatures[i]->name, name) == 0) {
            wifiFeatures[i]->start(wifiFeatures[i]->ctx);
            break;
        }
    }
}
