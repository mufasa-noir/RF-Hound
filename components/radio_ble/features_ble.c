#include "feature.h"

const featureCategory_t gCategoryBle = {
    .name = "ble",
    .enter = bleStart,
    .exit = bleStop,
};