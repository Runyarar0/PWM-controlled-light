#include "stm32f0xx.h"
#include "adc.h"

//track last converted channel
static volatile uint16_t ldrValues[3] = {0, 0, 0};
static volatile uint8_t lastChannel = 0;
static volatile uint8_t nextChannel = 0;

//adc initialization for three ldrs
void ADC_Init(void) {
    //enable gpioa clock
    RCC->AHBENR |= (1 << 17);
    //enable adc1 clock
    RCC->APB2ENR |= (1 << 9);

    //pa0, pa1, pa4 analog mode
    GPIOA->MODER |= (3 << (0*2)) | (3 << (1*2)) | (3 << (4*2));

    //adc calibration
    ADC1->CR |= (1 << 31);
    while(ADC1->CR & (1 << 31));

    //maximum sampling time
    ADC1->SMPR = 0x07;

    //enable eoc interrupt
    ADC1->IER |= (1 << 2);

    //enable adc
    ADC1->CR |= (1 << 0);
    while(!(ADC1->ISR & (1 << 0)));

    //configure nvic
    NVIC_SetPriority(ADC1_IRQn, 3);
    NVIC_EnableIRQ(ADC1_IRQn);

    nextChannel = 0;

    //start first conversion
    ADC_StartNextChannel();
}

//adc interrupt handler
void ADC1_IRQHandler(void) {
    if(ADC1->ISR & (1 << 2)) {
        uint16_t val = ADC1->DR;
        if(lastChannel == 0) ldrValues[0] = val;
        else if(lastChannel == 1) ldrValues[1] = val;
        else if(lastChannel == 4) ldrValues[2] = val;

        //start next conversion
        ADC_StartNextChannel();
    }
}

//start next adc conversion
void ADC_StartNextChannel(void) {
    if(nextChannel == 0) {
        ADC1->CHSELR = (1 << 0);
        lastChannel = 0;
        nextChannel = 1;
    }
    else if(nextChannel == 1) {
        ADC1->CHSELR = (1 << 1);
        lastChannel = 1;
        nextChannel = 4;
    }
    else {
        ADC1->CHSELR = (1 << 4);
        lastChannel = 4;
        nextChannel = 0;
    }
    ADC1->CR |= (1 << 2);
}

//get ldr reading (0=pa0, 1=pa1, 2=pa4)
uint16_t ADC_GetLDR(uint8_t channel) {
    if(channel > 2) return 0;
    return ldrValues[channel];
}

//alternative name for compatibility
uint16_t ADC_Read(uint8_t channel) {
    return ADC_GetLDR(channel);
}
