#include "mock_lcd_hd44780_driver.h"
#include "app_config.h"
#include <string.h>


static char screen[LCD_ROWS][LCD_COLS + 1u];
static uint8_t cursor_row;
static uint8_t cursor_col;
static uint16_t write_count;

static void clear_screen(void)
{
    for (uint8_t r = 0u; r < LCD_ROWS; r++)
    {
        memset(screen[r], ' ', LCD_COLS);
        screen[r][LCD_COLS] = '\0';
    }
    cursor_row = 0u;
    cursor_col = 0u;
}

void lcd_init(void)
{
    clear_screen();
    write_count = 0u;
}

void lcd_clear(void)
{
    clear_screen();
    write_count++;
}

void lcd_set_cursor(uint8_t row, uint8_t col)
{
    if (row >= LCD_ROWS || col >= LCD_COLS) { return; }

    cursor_row = row;
    cursor_col = col;
    write_count++;
}

void lcd_putc(char c)
{
    if (cursor_col < LCD_COLS)
    {
        screen[cursor_row][cursor_col] = c;
        cursor_col++;
    }

    write_count++;
}

void lcd_puts(const char *str)
{
    if (str == NULL) { return; }

    size_t length = strlen(str);
    uint8_t remaining = LCD_COLS - cursor_col;
    if (length > remaining) { length = remaining; }

    memcpy(&screen[cursor_row][cursor_col], str, length);

    cursor_col += (uint8_t)length;
    write_count++;
}

void mock_lcd_reset(void)
{
    lcd_init();
}

const char* mock_lcd_get_line(uint8_t row)
{
    if (row >= LCD_ROWS) { return NULL; }

    return screen[row];
}

uint16_t mock_lcd_get_write_count(void)
{
    return write_count;
}
