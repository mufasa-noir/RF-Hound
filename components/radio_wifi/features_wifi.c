#include "feature.h"
#include "radio_wifi.h"

const feature_category_t g_category_wifi = {
    .name = "wifi",
    .enter = wifi_start,
    .exit = wifi_stop,
};

const feature_t *const wifi_features[] = {
    &wifi_ap_sta_enum,
    &wifi_sta_deauth,
    &wifi_pmkid_handshake_capture,
    &wifi_captive_portal,
    &wifi_evil_portal,
    &wifi_24ghz_jamming,
    &wifi_packet_monitoring_injection,
    &wifi_beacon_flooding
};

const size_t wifi_feature_count = sizeof(wifi_features) / sizeof(wifi_features[0]);

void wifi_feature_lookup(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data) {
    const char *name = (const char *)event_data;
    for (size_t i = 0; i < wifi_feature_count; i++) {
        if (strcmp(wifi_features[i]->name, name) == 0) {
            wifi_features[i]->start(wifi_features[i]->ctx);
            break;
        }
    }
}
