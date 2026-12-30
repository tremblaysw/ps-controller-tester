#include "mock_lcd_hd44780_driver.h"
#include "app_config.h"
#include <string.h>


static char screen[LCD_ROWS][LCD_COLS + 1u];
static uint8_t cursor_row;
static uint8_t cursor_col;
static uint16_t write_count;

static uint8_t custom_chars[LCD_CUSTOM_CHAR_SLOTS][LCD_CUSTOM_CHAR_ROWS];
static bool is_custom_char_written[LCD_CUSTOM_CHAR_SLOTS];

static bool was_init_called;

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

    memset(custom_chars, 0, sizeof(custom_chars));
    memset(is_custom_char_written, 0, sizeof(is_custom_char_written));

    write_count = 0u;
    was_init_called = true;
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

void lcd_create_char(uint8_t location, const uint8_t charmap[LCD_CUSTOM_CHAR_ROWS])
{
    if (location >= LCD_CUSTOM_CHAR_SLOTS || charmap == NULL) { return; }

    memcpy(custom_chars[location], charmap, LCD_CUSTOM_CHAR_ROWS);
    is_custom_char_written[location] = true;
    write_count++;
}

void mock_lcd_reset(void)
{
    lcd_init();
    was_init_called = false;
}

const char *mock_lcd_get_line(uint8_t row)
{
    if (row >= LCD_ROWS) { return NULL; }

    return screen[row];
}

uint16_t mock_lcd_get_write_count(void)
{
    return write_count;
}

bool mock_lcd_get_custom_char(uint8_t location, uint8_t out_charmap[LCD_CUSTOM_CHAR_ROWS])
{
    if (location >= LCD_CUSTOM_CHAR_SLOTS || out_charmap == NULL || !is_custom_char_written[location]) { return false; }

    memcpy(out_charmap, custom_chars[location], LCD_CUSTOM_CHAR_ROWS);
    return true;
}

bool mock_lcd_was_init_called(void)
{
    return was_init_called;
}
