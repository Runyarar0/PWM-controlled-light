#include "power.h"

//checking if woke from standby
uint8_t power_woke_from_standby(void) {
    RCC->APB1ENR |= RCC_APB1ENR_PWREN;
    if(PWR->CSR & PWR_CSR_SBF) {
        return 1;
    }
    return 0;
}

//cleariing  standby and wakeup flags
void power_clear_flags(void) {
    RCC->APB1ENR |= RCC_APB1ENR_PWREN;
    PWR->CR |= PWR_CR_CSBF;
    PWR->CR |= PWR_CR_CWUF;
}

///wakeup mode
void power_wakeup_init(void) {
    RCC->APB1ENR |= RCC_APB1ENR_PWREN;

    PWR->CR |= PWR_CR_CSBF;
    PWR->CR |= PWR_CR_CWUF;
    PWR->CSR |= PWR_CSR_EWUP2;
}

void power_enter_standby(void) {
    //enableing clock
    RCC->APB1ENR |= RCC_APB1ENR_PWREN;
    PWR->CR |= PWR_CR_CWUF;
    PWR->CR |= PWR_CR_CSBF;
    PWR->CR |= PWR_CR_PDDS;
    SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;

    __WFI();
}

