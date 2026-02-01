#ifndef USART_H
#define USART_H

#include "stm32f0xx.h"

void USART2_Init(void);
void USART2_Write(char c);
void USART2_Print(char *s);

#endif
