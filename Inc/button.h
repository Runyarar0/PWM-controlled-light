#ifndef BUTTON_H
#define BUTTON_H
#include "stm32f0xx.h"
#define BUTTON_PIN 13
void button_init(void);
uint8_t button_is_pressed(void);

#endif
