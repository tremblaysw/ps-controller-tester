#include "app_config.h"
#include "lcd_hd44780_driver.h"
#include "mock_hal_gpio.h"
#include "mock_hal_spi.h"
#include "mock_hal_timer.h"
#include "unity.h"
#include <string.h>


#define POWER_UP_DELAY_US 40000u
#define CLEAR_DELAY_US    2000u
#define WRITE_DELAY_US    50u
#define CLEAR_CMD         0x01u

void setUp(void)
{
    lcd_init();

    mock_hal_gpio_reset();
    mock_hal_spi_reset();
    mock_hal_timer_reset();
}

void tearDown(void)
{
}

void test_lcd_driver_init_waits_for_power_up_and_sends_init_sequence(void)
{
    lcd_init();

    TEST_ASSERT_GREATER_OR_EQUAL_UINT32(POWER_UP_DELAY_US + CLEAR_DELAY_US, mock_hal_timer_get_total_delay_us());

    TEST_ASSERT_EQUAL_UINT8(5u, mock_hal_spi_get_tx_count());
    TEST_ASSERT_EQUAL_HEX8(0x00u, mock_hal_spi_get_tx_byte(0u));     // from sr_init clearing the shift register
    TEST_ASSERT_EQUAL_HEX8(0x38u, mock_hal_spi_get_tx_byte(1u));     // function set: 8-bit, 2-line, 5x8 font
    TEST_ASSERT_EQUAL_HEX8(0x0Cu, mock_hal_spi_get_tx_byte(2u));     // display on, cursor off, blink off
    TEST_ASSERT_EQUAL_HEX8(CLEAR_CMD, mock_hal_spi_get_tx_byte(3u)); // clear display
    TEST_ASSERT_EQUAL_HEX8(0x06u, mock_hal_spi_get_tx_byte(4u));     // entry mode: increment cursor, no shift

    hal_gpio_pin_t pin;
    hal_gpio_state_t state;

    // 0 to 2 from sr_init
    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(3u, &pin, &state));
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_LCD_RS, pin);
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_LOW, state);

    // 4 and 5 from sr_write(0x38);
    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(6u, &pin, &state));
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_LCD_EN, pin);
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_HIGH, state);

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(7u, &pin, &state));
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_LCD_EN, pin);
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_LOW, state);
}

void test_lcd_driver_putc_sets_rs_high_transfers_char_and_pulses_en_high_then_low(void)
{
    lcd_putc('A');

    hal_gpio_pin_t pin;
    hal_gpio_state_t state;

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(0u, &pin, &state));
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_LCD_RS, pin);
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_HIGH, state);

    TEST_ASSERT_EQUAL_UINT8(1u, mock_hal_spi_get_tx_count());
    TEST_ASSERT_EQUAL_HEX8((uint8_t)'A', mock_hal_spi_get_tx_byte(0u));

    // 1 and 2 from sr_write('A')
    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(3u, &pin, &state));
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_LCD_EN, pin);
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_HIGH, state);

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(4u, &pin, &state));
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_LCD_EN, pin);
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_LOW, state);

    TEST_ASSERT_GREATER_OR_EQUAL_UINT32(WRITE_DELAY_US, mock_hal_timer_get_total_delay_us());
}

void test_lcd_driver_clear_sets_rs_low_sends_0x01_waits_for_clear_delay_and_pulses_en_high_then_low(void)
{
    lcd_clear();

    hal_gpio_pin_t pin;
    hal_gpio_state_t state;

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(0u, &pin, &state));
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_LCD_RS, pin);
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_LOW, state);

    TEST_ASSERT_EQUAL_UINT8(1u, mock_hal_spi_get_tx_count());
    TEST_ASSERT_EQUAL_HEX8(CLEAR_CMD, mock_hal_spi_get_tx_byte(0u));

    // 1 and 2 from sr_write(0x01)
    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(3u, &pin, &state));
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_LCD_EN, pin);
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_HIGH, state);

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(4u, &pin, &state));
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_LCD_EN, pin);
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_LOW, state);

    TEST_ASSERT_GREATER_OR_EQUAL_UINT32(CLEAR_DELAY_US, mock_hal_timer_get_total_delay_us());
}

void test_lcd_driver_set_cursor_sends_ddram_address_for_row_0(void)
{
    lcd_set_cursor(0u, 2u);

    hal_gpio_pin_t pin;
    hal_gpio_state_t state;

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(0u, &pin, &state));
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_LCD_RS, pin);
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_LOW, state);

    TEST_ASSERT_EQUAL_UINT8(1u, mock_hal_spi_get_tx_count());
    TEST_ASSERT_EQUAL_HEX8(0x80u + 2u, mock_hal_spi_get_tx_byte(0u));
}

void test_lcd_driver_set_cursor_sends_ddram_address_for_row_1(void)
{
    lcd_set_cursor(1u, 7u);

    hal_gpio_pin_t pin;
    hal_gpio_state_t state;

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(0u, &pin, &state));
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_LCD_RS, pin);
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_LOW, state);

    TEST_ASSERT_EQUAL_UINT8(1u, mock_hal_spi_get_tx_count());
    TEST_ASSERT_EQUAL_HEX8(0xC0u + 7u, mock_hal_spi_get_tx_byte(0u));
}

void test_lcd_driver_set_cursor_ignores_out_of_bounds_coordinates(void)
{
    lcd_set_cursor(LCD_ROWS, 0u);
    lcd_set_cursor(0u, LCD_COLS);

    TEST_ASSERT_EQUAL_UINT8(0u, mock_hal_spi_get_tx_count());
    TEST_ASSERT_EQUAL_UINT8(0u, mock_hal_gpio_get_write_count());
}

void test_lcd_puts_transfers_each_character_with_rs_high(void)
{
    const char *str = "testing";
    uint8_t len = strlen(str);

    lcd_puts(str);

    hal_gpio_pin_t pin;
    hal_gpio_state_t state;

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(0u, &pin, &state));
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_LCD_RS, pin);
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_HIGH, state);

    TEST_ASSERT_EQUAL_UINT8(len, mock_hal_spi_get_tx_count());

    for (uint8_t i = 0u; i < len; i++)
    {
        TEST_ASSERT_EQUAL_HEX8(*str++, mock_hal_spi_get_tx_byte(i));
    }
}

void test_lcd_puts_ignores_null_pointer(void)
{
    lcd_puts(NULL);

    TEST_ASSERT_EQUAL_UINT8(0u, mock_hal_gpio_get_write_count());
    TEST_ASSERT_EQUAL_UINT8(0u, mock_hal_spi_get_tx_count());
}

void test_lcd_driver_puts_truncates_strings_longer_than_lcd_cols(void)
{
    const char *str = "this is a longer testing string that should get truncated at LCD_COLS length";

    lcd_puts(str);

    hal_gpio_pin_t pin;
    hal_gpio_state_t state;

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(0u, &pin, &state));
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_LCD_RS, pin);
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_HIGH, state);

    TEST_ASSERT_EQUAL_UINT8(LCD_COLS, mock_hal_spi_get_tx_count());

    for (uint8_t i = 0u; i < LCD_COLS; i++)
    {
        TEST_ASSERT_EQUAL_HEX8(*str++, mock_hal_spi_get_tx_byte(i));
    }
}

void test_lcd_driver_create_char_sets_cgram_address_writes_8_rows_and_restores_ddram(void)
{
    const uint8_t triangle_glyph[LCD_CUSTOM_CHAR_ROWS] = {
        0x00u, 0x04u, 0x0Au, 0x0Au, 0x11u, 0x11u, 0x1Fu, 0x00u
    };

    lcd_create_char(1u, triangle_glyph);

    // 1 byte CGRAM address (0x40 | (1 << 3) = 0x48) + 8 glyph rows + 1 byte DDRAM restore (0x80) = 10 bytes
    TEST_ASSERT_EQUAL_UINT8(10u, mock_hal_spi_get_tx_count());
    TEST_ASSERT_EQUAL_HEX8(0x48u, mock_hal_spi_get_tx_byte(0u));

    for (uint8_t i = 0u; i < LCD_CUSTOM_CHAR_ROWS; i++)
    {
        TEST_ASSERT_EQUAL_HEX8(triangle_glyph[i], mock_hal_spi_get_tx_byte(i + 1u));
    }

    TEST_ASSERT_EQUAL_HEX8(0x80u, mock_hal_spi_get_tx_byte(9u));

    hal_gpio_pin_t pin;
    hal_gpio_state_t state;

    // 0: RS low -> CGRAM command
    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(0u, &pin, &state));
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_LCD_RS, pin);
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_LOW, state);

    // 5: after RS(1), sr_write(2), EN high/low(2): RS high -> glyph data
    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(5u, &pin, &state));
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_LCD_RS, pin); // line 230
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_HIGH, state);

    // 9: after (1 cmd + 8 glyph) bytes sent * 5 gpio writes each: RS low -> DDRAM restore command
    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(45u, &pin, &state));
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_LCD_RS, pin);
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_LOW, state);
}

void test_lcd_driver_create_char_ignores_invalid_location(void)
{
    const uint8_t dummy_glyph[LCD_CUSTOM_CHAR_ROWS] = { 0u };

    lcd_create_char(LCD_CUSTOM_CHAR_SLOTS, dummy_glyph);

    TEST_ASSERT_EQUAL_UINT8(0u, mock_hal_spi_get_tx_count());
}

void test_lcd_driver_create_char_ignores_null_charmap(void)
{
    lcd_create_char(1u, NULL);

    TEST_ASSERT_EQUAL_UINT8(0u, mock_hal_spi_get_tx_count());
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_lcd_driver_init_waits_for_power_up_and_sends_init_sequence);
    RUN_TEST(test_lcd_driver_putc_sets_rs_high_transfers_char_and_pulses_en_high_then_low);
    RUN_TEST(test_lcd_driver_clear_sets_rs_low_sends_0x01_waits_for_clear_delay_and_pulses_en_high_then_low);
    RUN_TEST(test_lcd_driver_set_cursor_sends_ddram_address_for_row_0);
    RUN_TEST(test_lcd_driver_set_cursor_sends_ddram_address_for_row_1);
    RUN_TEST(test_lcd_driver_set_cursor_ignores_out_of_bounds_coordinates);
    RUN_TEST(test_lcd_puts_transfers_each_character_with_rs_high);
    RUN_TEST(test_lcd_puts_ignores_null_pointer);
    RUN_TEST(test_lcd_driver_puts_truncates_strings_longer_than_lcd_cols);
    RUN_TEST(test_lcd_driver_create_char_sets_cgram_address_writes_8_rows_and_restores_ddram);
    RUN_TEST(test_lcd_driver_create_char_ignores_invalid_location);
    RUN_TEST(test_lcd_driver_create_char_ignores_null_charmap);

    return UNITY_END();
}
