#include "wifi_secrets.h"
#include "wifi_service.h"
#include "camera_service.h"
#include "http_server_service.h"
#include "video_routes.h"

#include "esp_err.h"


void app_main(void)
{
    const WifiSettings wifi_settings = {
        .wifi_ssid = WIFI_NETWORK,
        .wifi_password = WIFI_PASSWORD,
    };
    ESP_ERROR_CHECK(wifi_service_init(&wifi_settings));

    ESP_ERROR_CHECK(camera_service_init());

    const ServerSettings video_server = {
        .tag = "video_server",
        .port = 81,
        .stack_size = 8192,
        .routes = video_routes,
        .routes_len = video_routes_len,
    };
    ESP_ERROR_CHECK(http_server_service_init(&video_server) ? ESP_OK : ESP_FAIL);
}
