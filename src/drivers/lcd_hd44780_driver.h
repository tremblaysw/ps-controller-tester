#ifndef LCD_HD44780_DRIVER_H
#define LCD_HD44780_DRIVER_H

#include "port.h"


void lcd_init(void);
void lcd_clear(void);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_putc(char c);
void lcd_puts(const char *str);

#endif // LCD_HD44780_DRIVER_H
