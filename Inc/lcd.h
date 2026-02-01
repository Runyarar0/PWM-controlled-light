#ifndef LCD_H
#define LCD_H

#include "stm32f0xx.h"


void lcd_init(void);
void lcd_clear(void);
void lcd_gotoXY(unsigned char column, unsigned char row);
void lcd_write_char(unsigned char data);
void lcd_print_string(char *s);
void lcd_update_display(uint16_t avg_light, uint8_t brightness);

#endif
