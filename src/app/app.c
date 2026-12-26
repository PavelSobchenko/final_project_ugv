#include "app.h"
#include "logger.h"
#include "drv8833.h"
#include "app_config.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

DRV8833Driver driver = {
    .left = {
        // IN1/IN2 swapped: with current motor wiring IN2 drives forward
        .forward = { .pin = MOTOR_IN2_PIN },
        .backward = { .pin = MOTOR_IN1_PIN },
    },
    .right = {
        // IN3/IN4 swapped: with current motor wiring IN4 drives forward
        .forward = { .pin = MOTOR_IN4_PIN },
        .backward = { .pin = MOTOR_IN3_PIN },
    },
    .pinSleep = MOTOT_EEP_PIN,
    .resolution = LEDC_TIMER_10_BIT,
    .freq = 1000,
    .speedMode = LEDC_LOW_SPEED_MODE,
    .timer = LEDC_TIMER_0,
};

Logger logger = {
    .tag = "driver test"
};

void appInit(void) {
    DRV8833DriverInit(&driver);
}

#define TEST_DRIVE_MS   (5 * 1000)
#define TEST_STOP_MS    300

static void runDriveTest(const char *name, float throttle, float steering) {
    logInfo(&logger, name);
    DRV8833DriverDrive(&driver, throttle, steering);
    vTaskDelay(pdMS_TO_TICKS(TEST_DRIVE_MS));

    // stop between tests to avoid current spikes on direction change
    DRV8833DriverDrive(&driver, 0.0f, 0.0f);
    vTaskDelay(pdMS_TO_TICKS(TEST_STOP_MS));
}

void appStart(void) {
    while(1) {
        // DRIVE TEST
        runDriveTest("straight forward",     0.8f,  0.0f);
        runDriveTest("straight backward",   -0.8f,  0.0f);
        runDriveTest("turn right",           0.4f,  0.1f);
        runDriveTest("turn left",            0.4f, -0.1f);
        runDriveTest("turn right in place",  0.0f,  0.5f);
        runDriveTest("turn left in place",   0.0f, -0.5f);
    }
}