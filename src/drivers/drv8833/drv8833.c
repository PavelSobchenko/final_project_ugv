#include "drv8833.h"

#include <math.h>
#include "driver/gpio.h"
#include "esp_err.h"

#define DUTY_MAX 1023
#define DUTY_MIN 350
#define STICK_DEADZONE 0.05f

static void setDuty(const DRV8833Driver *d, const DRV8833Input *in, uint32_t duty) {
    ledc_set_duty(d->speedMode, in->channel, duty);
    ledc_update_duty(d->speedMode, in->channel);
}

static void drv8833SetBridge(const DRV8833Driver *d, const DRV8833Bridge *b, float value) {
    if (value > 1.0f) value = 1.0f;
    if (value < -1.0f) value = -1.0f;

    float moduleValue = fabs(value);
    uint32_t duty = 0;
    if (moduleValue > STICK_DEADZONE) {
        duty = DUTY_MIN + (uint32_t)(moduleValue * (DUTY_MAX - DUTY_MIN));
    }

    if (value > 0) {
        setDuty(d, &b->backward, 0);
        setDuty(d, &b->forward, duty);
    } else {
        setDuty(d, &b->forward, 0);
        setDuty(d, &b->backward, duty);
    }
}

static esp_err_t drv8833InitInput(const DRV8833Driver *d, const DRV8833Input *in) {
    ledc_channel_config_t cfg = {
        .speed_mode = d->speedMode,
        .channel    = in->channel,
        .timer_sel  = d->timer,
        .gpio_num   = in->pin,
        .duty       = 0,
        .hpoint     = 0,
    };
    return ledc_channel_config(&cfg);
}

void DRV8833DriverInit(DRV8833Driver *d) {
    // setuo epp
    gpio_config_t conf = {
        .intr_type = GPIO_INTR_DISABLE,
        .mode = GPIO_MODE_OUTPUT,
        .pin_bit_mask = ((1ULL << d->pinSleep)),
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pull_up_en = GPIO_PULLUP_DISABLE
    };
    gpio_config(&conf);
    // disabled before pwm setup
    gpio_set_level(d->pinSleep, false);

    ledc_timer_config_t t = {
        .speed_mode      = d->speedMode,
        .timer_num       = d->timer,
        .duty_resolution = d->resolution,
        .freq_hz         = d->freq,
        .clk_cfg         = LEDC_AUTO_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&t));

    d->left.forward.channel = LEDC_CHANNEL_0;
    d->left.backward.channel = LEDC_CHANNEL_1;
    d->right.forward.channel = LEDC_CHANNEL_2;
    d->right.backward.channel = LEDC_CHANNEL_3;

    const DRV8833Input *inputs[] = {
        &d->left.forward,
        &d->left.backward,
        &d->right.forward,
        &d->right.backward,
    };

    for (size_t i = 0; i < sizeof(inputs) / sizeof(inputs[0]); i++) {
        ESP_ERROR_CHECK(drv8833InitInput(d, inputs[i]));
    }

    gpio_set_level(d->pinSleep, true);
}

void DRV8833DriverDrive(const DRV8833Driver *d, float throttle, float steering) {
    float left = throttle + steering;
    float right = throttle - steering;

    float maxModule = fmaxf(fabsf(left), fabsf(right));
    if (maxModule > 1.0f) {
        left  /= maxModule;
        right /= maxModule;
    }

    drv8833SetBridge(d, &d->left,  left);
    drv8833SetBridge(d, &d->right, right);
}