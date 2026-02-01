#include "buzzer.h"
#include "FreeRTOS.h"
#include "task.h"

void buzzer_init(void) {
	//timer for buzzer
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
    GPIOA->MODER &= ~(3 << 12);
    GPIOA->MODER |= (2 << 12);
    GPIOA->AFR[0] |= (1 << 24);


    TIM3->PSC = 7;
    TIM3->ARR = (1000000 / BUZZER_FREQUENCY) - 1;
    TIM3->CCMR1 |= (6 << 4);
    TIM3->CCMR1 |= TIM_CCMR1_OC1PE;
    TIM3->CCER |= TIM_CCER_CC1E;
    TIM3->CCR1 = TIM3->ARR / 2;
    TIM3->CR1 &= ~TIM_CR1_CEN;
}

//turn buzzer on
void buzzer_on(void) {
    TIM3->CR1 |= TIM_CR1_CEN;
}

//turn buzzer off
void buzzer_off(void) {
    TIM3->CR1 &= ~TIM_CR1_CEN;
}

//single beep
void buzzer_beep(uint16_t duration_ms) {
    buzzer_on();
    vTaskDelay(pdMS_TO_TICKS(duration_ms));
    buzzer_off();
}

//double beep for system health part
void buzzer_double_beep(void) {
    buzzer_beep(100);
    vTaskDelay(pdMS_TO_TICKS(100));
    buzzer_beep(100);
}
