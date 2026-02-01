#ifndef POWER_H
#define POWER_H

#include "stm32f0xx.h"

uint8_t power_woke_from_standby(void);


void power_clear_flags(void);
void power_wakeup_init(void);
void power_enter_standby(void);

#endif
