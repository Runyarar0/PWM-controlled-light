#include "button.h"
//health button is pc13
void button_init(void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOCEN;
    GPIOC->MODER &= ~(3 << (BUTTON_PIN * 2));
    GPIOC->PUPDR &= ~(3 << (BUTTON_PIN * 2));
    GPIOC->PUPDR |= (1 << (BUTTON_PIN * 2));
}

//checking if button is pressed
uint8_t button_is_pressed(void) {
    return !(GPIOC->IDR & (1 << BUTTON_PIN));
}
