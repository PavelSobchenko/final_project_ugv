#include "video_routes.h"
#include "camera_service.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "esp_err.h"

static esp_err_t stream_handler(httpd_req_t *req) {
    httpd_resp_set_type(req, "multipart/x-mixed-replace;boundary=frame");
    esp_err_t res = ESP_OK;

    while(res == ESP_OK) {
        uint8_t *jpg = NULL;
        size_t len = 0;
        if (camera_service_capture_jpeg(&jpg, &len) != ESP_OK) return ESP_FAIL;
        char head[96];
        int n = snprintf(head, sizeof(head),
            "--frame\r\nContent-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n",
            (unsigned)len);

        res = httpd_resp_send_chunk(req, head, n);
        if (res == ESP_OK) res = httpd_resp_send_chunk(req, (const char *)jpg, len);
        if (res == ESP_OK) res = httpd_resp_send_chunk(req, "\r\n", 2);
        free(jpg);
    }

    return res;
}

const httpd_uri_t video_routes[] = {
    { .uri = "/stream", .method = HTTP_GET, .handler = stream_handler },
};

const size_t video_routes_len = sizeof(video_routes) / sizeof(video_routes[0]);
