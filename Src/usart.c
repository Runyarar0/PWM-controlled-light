#include "stm32f0xx.h"
#include "usart.h"

#define BAUDRATE 9600


void USART2_Init(void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
    GPIOA->MODER &= ~((3<<4) | (3<<6));
    GPIOA->MODER |= (2<<4) | (2<<6);
    GPIOA->AFR[0] &= ~((0xF<<8) | (0xF<<12));
    GPIOA->AFR[0] |= ((1<<8) | (1<<12));
    USART2->BRR = 8000000 / BAUDRATE;
    USART2->CR1 |= USART_CR1_TE | USART_CR1_UE;
    while(!(USART2->ISR & USART_ISR_TEACK));
}

//writing single character
void USART2_Write(char c) {
    while(!(USART2->ISR & USART_ISR_TXE));
    USART2->TDR = c;
}

void USART2_Print(char *s) {
    while(*s) {
        USART2_Write(*s++);
    }
}
