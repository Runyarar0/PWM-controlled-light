#include "lcd.h"
#include "FreeRTOS.h"
#include "task.h"

#define MASK(x) (1UL << (x))

//delay function using freertos
void delay_ms(int t_ms) {
    vTaskDelay(pdMS_TO_TICKS(t_ms));
}

//lcd pin setup
void lcd_setup_pins(void) {

    RCC->AHBENR |= MASK(18);


    GPIOB->MODER &= ~(0x3FFFFF);
    GPIOB->MODER |= (0x155555);
}

//send 8-bit data to lcd d0-d7
void lcd_write_D0_D7(unsigned char data) {
    //d0
    if(data & 0x01) GPIOB->ODR |= (1 << 2);
    else GPIOB->ODR &= ~(1 << 2);

    //d1
    if(data & 0x02) GPIOB->ODR |= (1 << 3);
    else GPIOB->ODR &= ~(1 << 3);

    //d2
    if(data & 0x04) GPIOB->ODR |= (1 << 4);
    else GPIOB->ODR &= ~(1 << 4);

    //d3
    if(data & 0x08) GPIOB->ODR |= (1 << 5);
    else GPIOB->ODR &= ~(1 << 5);

    //d4
    if(data & 0x10) GPIOB->ODR |= (1 << 6);
    else GPIOB->ODR &= ~(1 << 6);

    //d5
    if(data & 0x20) GPIOB->ODR |= (1 << 7);
    else GPIOB->ODR &= ~(1 << 7);

    //d6
    if(data & 0x40) GPIOB->ODR |= (1 << 8);
    else GPIOB->ODR &= ~(1 << 8);

    //d7
    if(data & 0x80) GPIOB->ODR |= (1 << 9);
    else GPIOB->ODR &= ~(1 << 9);
}

//write command to lcd
static void lcd_write_command(unsigned char command) {
    delay_ms(2);
    GPIOB->ODR &= ~MASK(0);
    GPIOB->ODR &= ~MASK(1);
    lcd_write_D0_D7(command);
    GPIOB->ODR |= MASK(1);
    delay_ms(1);
    GPIOB->ODR &= ~MASK(1);
}

//write character
void lcd_write_char(unsigned char data) {
    delay_ms(2);
    GPIOB->ODR |= MASK(0);
    GPIOB->ODR &= ~MASK(1);
    lcd_write_D0_D7(data);
    GPIOB->ODR |= MASK(1);
    delay_ms(1);
    GPIOB->ODR &= ~MASK(1);
}


void lcd_init(void) {
    lcd_setup_pins();
    delay_ms(20);
    lcd_write_command(0x38);
    lcd_write_command(0x0C);
    lcd_write_command(0x06);
    lcd_write_command(0x01);
    delay_ms(2);
}

//lcd clear
void lcd_clear(void) {
    lcd_write_command(0x01);
    delay_ms(2);
}

//setting cursor position
void lcd_gotoXY(unsigned char column, unsigned char row) {
    unsigned char address;
    address = (row == 0) ? (0x80 + column) : (0xC0 + column);
    lcd_write_command(address);
}

//printing a string
void lcd_print_string(char *s) {
    while(*s) {
        lcd_write_char(*s++);
    }
}

//printing number on lcd
static void lcd_print_number(uint32_t num) {
    char buffer[12];
    int i = 0;

    if(num == 0) {
        lcd_write_char('0');
        return;
    }

    while(num > 0) {
        buffer[i++] = '0' + (num % 10);
        num /= 10;
    }

    while(i > 0) {
        lcd_write_char(buffer[--i]);
    }
}

//updating lcd with current status
void lcd_update_display(uint16_t avg_light, uint8_t brightness) {
    lcd_gotoXY(0, 0);
    lcd_print_string("Light:");
    lcd_print_number(avg_light);
    lcd_print_string("    ");

    lcd_gotoXY(0, 1);
    lcd_print_string("LED:");
    lcd_print_number(brightness);
    lcd_print_string("%   ");
}
