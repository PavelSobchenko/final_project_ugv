#pragma once

#include <stdint.h>
#include <stddef.h>
#include <esp_http_server.h>

typedef struct ServerSettings ServerSettings;

struct ServerSettings {
    const char *tag;
    uint16_t port;
    uint16_t stack_size;
    const httpd_uri_t *routes;
    size_t routes_len;
};

httpd_handle_t http_server_service_init(const ServerSettings *settings);