#pragma once

#include "esp_err.h"

typedef struct WifiSettings WifiSettings;

struct WifiSettings {
    const char *wifi_ssid;
    const char *wifi_password;
};

esp_err_t wifi_service_init(const WifiSettings *settings);
