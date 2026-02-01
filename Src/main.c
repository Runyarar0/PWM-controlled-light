#include "stm32f0xx.h"
#include "FreeRTOS.h"
#include "task.h"
#include "adc.h"
#include "lcd.h"
#include "usart.h"
#include "pwm.h"
#include "heartbeat.h"
#include "buzzer.h"


static void int_to_str(uint16_t v, char *buf){
    char tmp[6]; int i=0,j=0;
    if(v==0){ buf[0]='0'; buf[1]='\0'; return; }
    while(v>0){ tmp[i++]='0'+(v%10); v/=10; }
    while(i>0){ buf[j++]=tmp[--i]; } buf[j]='\0';
}

//threshold for beeping
#define LDR_THRESHOLD   200

//heartbeat task
void heartbeat_task(void *params){
    while(1){
        heartbeat_on();
        vTaskDelay(pdMS_TO_TICKS(100));
        heartbeat_off();
        vTaskDelay(pdMS_TO_TICKS(900));
    }
}


void system_health_task(void *params){
    RCC->AHBENR |= RCC_AHBENR_GPIOCEN;
    GPIOC->MODER &= ~(3UL<<26);
    GPIOC->PUPDR &= ~(3UL<<26);
    GPIOC->PUPDR |=  (1UL<<26);

    while(1){
        if(!(GPIOC->IDR & (1<<13))){
            //short beeps for button
            buzzer_on(); vTaskDelay(pdMS_TO_TICKS(50)); buzzer_off();
            vTaskDelay(pdMS_TO_TICKS(100));
            buzzer_on(); vTaskDelay(pdMS_TO_TICKS(50)); buzzer_off();

            //waiting forbutton released
            while(!(GPIOC->IDR & (1<<13))){
                vTaskDelay(pdMS_TO_TICKS(50));
            }
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}


static uint8_t map_ldr_to_brightness(uint16_t avg){
    if(avg < 500) return 100;
    else if(avg < 1000) return 80;
    else if(avg < 1500) return 60;
    else if(avg < 2500) return 40;
    else return 20;
}


void ldr_lcd_task(void *params){
    uint16_t ldr1,ldr2,ldr3,avg;
    uint8_t brightness, prev_brightness=0;
    char buf[6];
    uint8_t buzzer_state = 0;

    lcd_init();
    lcd_clear();
    USART2_Print("SYSTEM START\r\nLCD WORKING\r\n");

    while(1){
        //read ldr values
        ldr1 = ADC_GetLDR(0);
        ldr2 = ADC_GetLDR(1);
        ldr3 = ADC_GetLDR(2);
        avg = (ldr1 + ldr2 + ldr3)/3;

        //mapping averages rt brightness
        brightness = map_ldr_to_brightness(avg);
        if(brightness != prev_brightness){
            pwm_set_brightness(brightness);
            prev_brightness = brightness;
        }

        //threshold buzzer turns on and off every few seocns
        if(avg < LDR_THRESHOLD){
            if(buzzer_state){
                buzzer_off();
                buzzer_state = 0;
            } else {
                buzzer_on();
                buzzer_state = 1;
            }
            vTaskDelay(pdMS_TO_TICKS(2));
        } else {
            buzzer_off();
            buzzer_state = 0;
        }

        //lcd stuff
        lcd_gotoXY(0,0);
        lcd_print_string("AVG:");
        int_to_str(avg,buf); lcd_print_string(buf);
        lcd_print_string("   "); // clear leftover digits
        lcd_print_string("L3:");
        int_to_str(ldr3,buf); lcd_print_string(buf);
        lcd_print_string("   ");

        lcd_gotoXY(0,1);
        lcd_print_string("L1:");
        int_to_str(ldr1,buf); lcd_print_string(buf);
        lcd_print_string("   ");
        lcd_print_string("L2:");
        int_to_str(ldr2,buf); lcd_print_string(buf);
        lcd_print_string("   ");

        //usart stuff
        USART2_Print("LDR1="); int_to_str(ldr1,buf); USART2_Print(buf);
        USART2_Print(" LDR2="); int_to_str(ldr2,buf); USART2_Print(buf);
        USART2_Print(" LDR3="); int_to_str(ldr3,buf); USART2_Print(buf);
        USART2_Print(" AVG="); int_to_str(avg,buf); USART2_Print(buf);
        USART2_Print(" BR="); int_to_str(brightness,buf); USART2_Print(buf); USART2_Print("%\r\n");

        vTaskDelay(pdMS_TO_TICKS(300));
    }
}


int main(void){
    USART2_Init();
    ADC_Init();
    pwm_init();
    heartbeat_init();
    buzzer_init();
//crteate tasks
    xTaskCreate(heartbeat_task,"HB",200,NULL,1,NULL);
    xTaskCreate(ldr_lcd_task,"LDR_LCD",300,NULL,2,NULL);
    xTaskCreate(system_health_task,"SYS_HEALTH",128,NULL,1,NULL);

    vTaskStartScheduler();

    while(1);
}
