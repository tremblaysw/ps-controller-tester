#ifndef MOCK_LCD_HD44780_DRIVER_H
#define MOCK_LCD_HD44780_DRIVER_H

#include "lcd_hd44780_driver.h"


void mock_lcd_reset(void);
const char* mock_lcd_get_line(uint8_t row);
uint16_t mock_lcd_get_write_count(void);

#endif // MOCK_LCD_HD44780_DRIVER_H
