#include "app.h"
#include "app_config.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void appInit(void) {
    // TODO
}

void appStart(void) {
    while(1) {
        // TODO
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}