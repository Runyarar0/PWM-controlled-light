#ifndef ADC_H
#define ADC_H

#include "stm32f0xx.h"

//initialize adc for three ldrs
void ADC_Init(void);

//start next adc channel conversion
void ADC_StartNextChannel(void);

//get ldr reading (0=pa0, 1=pa1, 2=pa4)
uint16_t ADC_GetLDR(uint8_t channel);

//alternative name for compatibility
uint16_t ADC_Read(uint8_t channel);

#endif
