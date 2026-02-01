#include "keypad.h"
#include "stm32f0xx.h"
#include "FreeRTOS.h"
#include "task.h"
#include "pwm.h"
#include "lcd.h"
#include "buzzer.h"

volatile uint8_t g_manual_lock = 0;
volatile uint8_t g_system_active = 1;

char keypad_map[4][4] = {
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};

void KEYPAD_Init(void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOCEN;
    GPIOC->MODER &= ~0x0000FFFF;
    GPIOC->MODER |= 0x00000055;
    GPIOC->PUPDR &= ~0x0000FF00;
    GPIOC->PUPDR |= 0x00005500;
    GPIOC->ODR |= 0x000F;
}

void Enter_Standby_Mode(void){
    lcd_clear();
    lcd_gotoXY(0,0);
    lcd_print_string("STANDBY MODE");
    lcd_gotoXY(0,1);
    lcd_print_string("RESET TO WAKE");
    pwm_set_brightness(0);
    buzzer_beep(500);
    PWR->CR |= PWR_CR_PDDS;
    SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;
    __WFI();
}

void KEYPAD_Process(void) {
    for(int r=0; r<4; r++){
        GPIOC->ODR = 0x000F;
        GPIOC->ODR &= ~(1<<r);
        vTaskDelay(pdMS_TO_TICKS(5));
        for(int c=0; c<4; c++){
            if(!(GPIOC->IDR & (1<<(c+4)))){
                char key = keypad_map[r][c];
                buzzer_beep(30);

                //manual brightness using buttons 1-9
                if(key >= '1' && key <= '9'){
                    g_manual_lock = 1;
                    int val = key - '1';
                    int brightness = 100 - (val*12);
                    if(brightness < 0) brightness = 0;
                    pwm_set_brightness((uint8_t)brightness);
                }
                //return to smart mode
                else if(key == '*'){
                    g_manual_lock = 0;
                }
                //standby using#
                else if(key == '#'){
                    g_system_active = 0;
                    Enter_Standby_Mode();
                }

                //waitings for release
                while(!(GPIOC->IDR & (1<<(c+4)))) vTaskDelay(pdMS_TO_TICKS(20));
            }
        }
    }
}

void keypad_task(void *params){
    KEYPAD_Init();
    while(1){
        if(g_system_active) KEYPAD_Process();
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
