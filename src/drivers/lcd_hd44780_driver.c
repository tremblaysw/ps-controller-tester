#include "lcd_hd44780_driver.h"
#include "app_config.h"
#include "hal_gpio.h"
#include "hal_timer.h"
#include "sr_74hc595_driver.h"


#define POWER_UP_DELAY_US   40000u
#define CLEAR_HOME_DELAY_US 2000u
#define WRITE_DELAY_US      50u
#define CGRAM_ADDR_SHIFT    3u

#define CLEAR_CMD           0x01u
#define HOME_CMD            0x02u
#define FUNCTION_SET_CMD    0x38u
#define DISPLAY_CTRL_CMD    0x0Cu
#define ENTRY_MODE_SET_CMD  0x06u
#define CURSOR_ROW_0_CMD    0x80u
#define CURSOR_ROW_1_CMD    0xC0u
#define CGRAM_ADDR_CMD      0x40u

static void lcd_send_byte(uint8_t data, bool is_command)
{
    hal_gpio_write(HAL_PIN_LCD_RS, is_command ? HAL_GPIO_LOW : HAL_GPIO_HIGH);

    sr_write(data);

    hal_gpio_write(HAL_PIN_LCD_EN, HAL_GPIO_HIGH);
    hal_timer_delay_us(5u);
    hal_gpio_write(HAL_PIN_LCD_EN, HAL_GPIO_LOW);

    if (is_command && (data == CLEAR_CMD || data == HOME_CMD))
    {
        hal_timer_delay_us(CLEAR_HOME_DELAY_US);
    }
    else
    {
        hal_timer_delay_us(WRITE_DELAY_US);
    }
}

void lcd_init(void)
{
    sr_init();

    hal_timer_delay_us(POWER_UP_DELAY_US);

    lcd_send_byte(FUNCTION_SET_CMD, true);
    lcd_send_byte(DISPLAY_CTRL_CMD, true);
    lcd_send_byte(CLEAR_CMD, true);
    lcd_send_byte(ENTRY_MODE_SET_CMD, true);
}

void lcd_clear(void)
{
    lcd_send_byte(CLEAR_CMD, true);
}

void lcd_set_cursor(uint8_t row, uint8_t col)
{
    if (row >= LCD_ROWS || col >= LCD_COLS) { return; }

    lcd_send_byte((row == 0u ? CURSOR_ROW_0_CMD : CURSOR_ROW_1_CMD) + col, true);
}

void lcd_putc(char c)
{
    lcd_send_byte((uint8_t)c, false);
}

void lcd_puts(const char *str)
{
    if (!str) { return; }

    uint8_t count = 0u;
    while (*str && count < LCD_COLS)
    {
        count++;
        lcd_putc(*str++);
    }
}

void lcd_create_char(uint8_t location, const uint8_t charmap[LCD_CUSTOM_CHAR_ROWS])
{
    if (location >= LCD_CUSTOM_CHAR_SLOTS || charmap == NULL) { return; }

    lcd_send_byte(CGRAM_ADDR_CMD | (uint8_t)(location << CGRAM_ADDR_SHIFT), true);

    for (uint8_t i = 0u; i < LCD_CUSTOM_CHAR_ROWS; i++)
    {
        lcd_putc(charmap[i]);
    }

    lcd_set_cursor(0u, 0u);
}
