#pragma once

#include <stdint.h>
#include <stddef.h>
#include "esp_err.h"

esp_err_t camera_service_init(void);
esp_err_t camera_service_capture_jpeg(uint8_t **jpg, size_t *len);
