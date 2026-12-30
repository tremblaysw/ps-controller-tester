#ifndef MOCK_LCD_HD44780_DRIVER_H
#define MOCK_LCD_HD44780_DRIVER_H

#include "lcd_hd44780_driver.h"


void mock_lcd_reset(void);
const char *mock_lcd_get_line(uint8_t row);
uint16_t mock_lcd_get_write_count(void);
bool mock_lcd_get_custom_char(uint8_t location, uint8_t out_charmap[LCD_CUSTOM_CHAR_ROWS]);
bool mock_lcd_was_init_called(void);

#endif // MOCK_LCD_HD44780_DRIVER_H
