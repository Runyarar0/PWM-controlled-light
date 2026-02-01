#ifndef HEARTBEAT_H
#define HEARTBEAT_H

#include "stm32f0xx.h"

//heartbeat led pin on pa5
#define HEARTBEAT_PIN 5

//initialize heartbeat led
void heartbeat_init(void);

//turn heartbeat on
void heartbeat_on(void);

//turn heartbeat off
void heartbeat_off(void);

//toggle heartbeat
void heartbeat_toggle(void);

#endif
