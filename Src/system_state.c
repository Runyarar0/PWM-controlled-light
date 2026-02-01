#include "system_state.h"

//ldr values
volatile uint16_t ldr1 = 0;
volatile uint16_t ldr2 = 0;
volatile uint16_t ldr3 = 0;
volatile uint16_t avg_light = 0;

//pwm
volatile uint16_t pwm_duty = 0;

//flags
volatile uint8_t health_request = 0;
volatile uint8_t health_beep_active = 0;
