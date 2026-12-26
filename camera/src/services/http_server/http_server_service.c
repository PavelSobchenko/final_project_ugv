#include "http_server_service.h"

#include "esp_log.h"
#include "esp_err.h"

httpd_handle_t http_server_service_init(const ServerSettings *settings) {
    httpd_handle_t server = NULL;
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    config.lru_purge_enable = true;
    config.server_port = settings->port;
    config.ctrl_port += settings->port;
    config.stack_size = settings->stack_size;

    // Start the httpd server
    ESP_LOGI(settings->tag, "Starting server on port: '%d'", config.server_port);
    if (httpd_start(&server, &config) == ESP_OK) {
        // Set URI handlers
        ESP_LOGI(settings->tag, "Registering URI handlers");
        for (size_t i = 0; i < settings->routes_len; i++) {
            httpd_register_uri_handler(server, &settings->routes[i]);
        }
        return server;
    }

    ESP_LOGI(settings->tag, "Error starting server!");
    return NULL;
}