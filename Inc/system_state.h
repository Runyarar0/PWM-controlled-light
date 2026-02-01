#ifndef SYSTEM_STATE_H
#define SYSTEM_STATE_H

#include <stdint.h>

//global light values
extern volatile uint16_t ldr1;
extern volatile uint16_t ldr2;
extern volatile uint16_t ldr3;
extern volatile uint16_t avg_light;

//pwm
extern volatile uint16_t pwm_duty;

//flags
extern volatile uint8_t health_request;
extern volatile uint8_t health_beep_active;

#endif
