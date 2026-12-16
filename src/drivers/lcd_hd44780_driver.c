#include "lcd_hd44780_driver.h"
#include "sr_74hc595_driver.h"
#include "hal_gpio.h"
#include "hal_timer.h"
#include "app_config.h"


#define POWER_UP_DELAY_US 40000U
#define CLEAR_HOME_DELAY_US 2000U
#define WRITE_DELAY_US 50U

#define CLEAR_CMD 0x01
#define HOME_CMD 0x02
#define FUNCTION_SET_CMD 0x38
#define DISPLAY_CTRL_CMD 0x0C
#define ENTRY_MODE_SET_CMD 0x06
#define CURSOR_ROW_0_CMD 0x80
#define CURSOR_ROW_1_CMD 0xC0

static void lcd_send_byte(uint8_t data, bool is_command)
{
    hal_gpio_write(HAL_PIN_LCD_RS, is_command ? HAL_GPIO_LOW : HAL_GPIO_HIGH);

    sr_write(data);

    hal_gpio_write(HAL_PIN_LCD_EN, HAL_GPIO_HIGH);
    hal_timer_delay_us(5);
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

    lcd_send_byte((row == 0U ? CURSOR_ROW_0_CMD : CURSOR_ROW_1_CMD) + col, true);
}

void lcd_putc(char c)
{
    lcd_send_byte((uint8_t)c, false);
}

void lcd_puts(const char *str)
{
    if (!str) { return; }

    uint8_t count = 0U;
    while (*str && count < LCD_COLS)
    {
        count++;
        lcd_putc(*str++);
    }
}
