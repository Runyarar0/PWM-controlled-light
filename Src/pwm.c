#include "pwm.h"

static uint8_t current_brightness = 0;

void pwm_init(void) {
    //enable gpioa and tim1 clock
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;

    //configuring pa8 asalt func
    GPIOA->MODER &= ~(3 << 16);
    GPIOA->MODER |= (2 << 16);
    GPIOA->AFR[1] |= (2 << 0);
    TIM1->PSC = 7;
    TIM1->ARR = 999;

    //configuring channel 1 in pwm mode 1
    TIM1->CCMR1 |= (6 << 4);
    TIM1->CCMR1 |= TIM_CCMR1_OC1PE;
    TIM1->CCER |= TIM_CCER_CC1E;
    TIM1->CCR1 = 0;
    TIM1->BDTR |= TIM_BDTR_MOE;
    TIM1->CR1 |= TIM_CR1_CEN;
    current_brightness = 0;
}


void pwm_set_brightness(uint8_t brightness_percent) {
    if(brightness_percent > 100) {
        brightness_percent = 100;
    }


    uint16_t ccr_value = (TIM1->ARR * brightness_percent) / 100;
    TIM1->CCR1 = ccr_value;

    current_brightness = brightness_percent;
}


uint8_t pwm_calculate_brightness(uint16_t light_level) {
    uint32_t brightness;

    brightness = ((4095 - light_level) * 100) / 4095;

    if(brightness > 100) {
        brightness = 100;
    }

    return (uint8_t)brightness;
}


void pwm_update_smooth(uint16_t light_level) {
    uint8_t target_brightness = pwm_calculate_brightness(light_level);

    //calculating difference
    int16_t diff = target_brightness - current_brightness;

    uint8_t step_size;

    if(diff > 20 || diff < -20) {
        step_size = 5;
    } else if(diff > 10 || diff < -10) {
        step_size = 3;
    } else if(diff > 5 || diff < -5) {
        step_size = 2;
    } else {
        step_size = 1;
    }


    if(diff > 0) {
        if(current_brightness + step_size <= target_brightness) {
            current_brightness += step_size;
        } else {
            current_brightness = target_brightness;
        }
    } else if(diff < 0) {
        if(current_brightness >= step_size && current_brightness - step_size >= target_brightness) {
            current_brightness -= step_size;
        } else {
            current_brightness = target_brightness;
        }
    }

    //update pwm
    pwm_set_brightness(current_brightness);
}

//getting current brightness
uint8_t pwm_get_current_brightness(void) {
    return current_brightness;
}
