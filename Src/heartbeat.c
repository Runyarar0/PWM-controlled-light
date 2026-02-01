#include "heartbeat.h"

//initialize heartbeat led on pa5
void heartbeat_init(void) {
    //enable gpioa clock
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

    //configure pa5 as output
    GPIOA->MODER &= ~(3UL << (HEARTBEAT_PIN * 2));
    GPIOA->MODER |= (1UL << (HEARTBEAT_PIN * 2));

    //initialize to off
    GPIOA->BSRR = (1UL << (HEARTBEAT_PIN + 16));
}

//turn heartbeat led on
void heartbeat_on(void) {
    GPIOA->BSRR = (1UL << HEARTBEAT_PIN);
}

//turn heartbeat led off
void heartbeat_off(void) {
    GPIOA->BSRR = (1UL << (HEARTBEAT_PIN + 16));
}

//toggle heartbeat led
void heartbeat_toggle(void) {
    GPIOA->ODR ^= (1UL << HEARTBEAT_PIN);
}
