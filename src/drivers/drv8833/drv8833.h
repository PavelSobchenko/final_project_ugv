#pragma once
#include <stdint.h>
#include "driver/ledc.h"

typedef struct DRV8833Driver DRV8833Driver;
typedef struct DRV8833Input DRV8833Input;
typedef struct DRV8833Bridge DRV8833Bridge;

struct DRV8833Input {
    uint8_t pin;
    ledc_channel_t channel;
};

struct DRV8833Bridge {
    DRV8833Input forward;
    DRV8833Input backward;
};

struct DRV8833Driver {
    DRV8833Bridge left; // A: IN1/IN2 -> OUT1/OUT2
    DRV8833Bridge right; // B: IN3/IN4 -> OUT3/OUT4
    uint8_t pinSleep;
    uint8_t pinFault;

    ledc_timer_t timer;
    ledc_mode_t speedMode;
    ledc_timer_bit_t resolution;
    uint32_t freq;
};

void DRV8833DriverInit(DRV8833Driver *d);
void DRV8833DriverDrive(const DRV8833Driver *d, float throttle, float steering);