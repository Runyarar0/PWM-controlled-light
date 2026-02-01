#ifndef BUZZER_DRIVER_H
#define BUZZER_DRIVER_H

#include "stm32f0xx.h"
#include <stdint.h>


#define BUZZER_FREQUENCY 2000
#define LOW_LIGHT_THRESHOLD 500
#define BUZZER_PIN 6


void buzzer_init(void);
void buzzer_beep(uint16_t duration_ms);
void buzzer_double_beep(void);
void buzzer_on(void);
void buzzer_off(void);

#endif
