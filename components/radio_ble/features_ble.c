#include feature.h

const feature_category_t g_category_ble = {
    .name = "ble",
    .enter = ble_start,
    .exit = ble_stop,
}