#ifndef PWM_H
#define PWM_H

#include "stm32f0xx.h"


void pwm_init(void);
void pwm_set_brightness(uint8_t brightness_percent);
uint8_t pwm_calculate_brightness(uint16_t light_level);
void pwm_update_smooth(uint16_t light_level);
uint8_t pwm_get_current_brightness(void);

#endif
