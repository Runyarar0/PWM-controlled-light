#ifndef WATCHDOG_H
#define WATCHDOG_H

#include "stm32f0xx.h"

void watchdog_init(void);
void watchdog_refresh(void);

#endif
