#ifndef LCD_HD44780_DRIVER_H
#define LCD_HD44780_DRIVER_H

#include "port.h"


#define LCD_CUSTOM_CHAR_SLOTS 8u
#define LCD_CUSTOM_CHAR_ROWS 8u

void lcd_init(void);
void lcd_clear(void);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_putc(char c);
void lcd_puts(const char *str);
void lcd_create_char(uint8_t location, const uint8_t charmap[LCD_CUSTOM_CHAR_ROWS]);

#endif // LCD_HD44780_DRIVER_H
