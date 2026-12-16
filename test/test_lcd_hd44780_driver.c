#include "unity.h"
#include "lcd_hd44780_driver.h"
#include "mock_hal_gpio.h"
#include "mock_hal_spi.h"
#include "mock_hal_timer.h"
#include "app_config.h"
#include <string.h>


#define POWER_UP_DELAY_US 40000U
#define CLEAR_DELAY_US 2000U
#define WRITE_DELAY_US 50U
#define CLEAR_CMD 0x01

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

    TEST_ASSERT_EQUAL_UINT8(5U, mock_hal_spi_get_tx_count());
    TEST_ASSERT_EQUAL_HEX8(0x00, mock_hal_spi_get_tx_byte(0U));  // from sr_init clearing the shift register
    TEST_ASSERT_EQUAL_HEX8(0x38, mock_hal_spi_get_tx_byte(1U));  // function set: 8-bit, 2-line, 5x8 font
    TEST_ASSERT_EQUAL_HEX8(0x0C, mock_hal_spi_get_tx_byte(2U));  // display on, cursor off, blink off
    TEST_ASSERT_EQUAL_HEX8(CLEAR_CMD, mock_hal_spi_get_tx_byte(3U));  // clear display
    TEST_ASSERT_EQUAL_HEX8(0x06, mock_hal_spi_get_tx_byte(4U));  // entry mode: increment cursor, no shift

    hal_gpio_pin_t pin;
    hal_gpio_state_t state;

    // 0 to 2 from sr_init
    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(3U, &pin, &state));
    TEST_ASSERT_EQUAL_INT(HAL_PIN_LCD_RS, pin);
    TEST_ASSERT_EQUAL_INT(HAL_GPIO_LOW, state);

    // 4 and 5 from sr_write(0x38);
    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(6U, &pin, &state));
    TEST_ASSERT_EQUAL_INT(HAL_PIN_LCD_EN, pin);
    TEST_ASSERT_EQUAL_INT(HAL_GPIO_HIGH, state);

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(7U, &pin, &state));
    TEST_ASSERT_EQUAL_INT(HAL_PIN_LCD_EN, pin);
    TEST_ASSERT_EQUAL_INT(HAL_GPIO_LOW, state);
}

void test_lcd_driver_putc_sets_rs_high_transfers_char_and_pulses_en_high_then_low(void)
{
    lcd_putc('A');

    hal_gpio_pin_t pin;
    hal_gpio_state_t state;

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(0U, &pin, &state));
    TEST_ASSERT_EQUAL_INT(HAL_PIN_LCD_RS, pin);
    TEST_ASSERT_EQUAL_INT(HAL_GPIO_HIGH, state);

    TEST_ASSERT_EQUAL_UINT8(1U, mock_hal_spi_get_tx_count());
    TEST_ASSERT_EQUAL_HEX8((uint8_t)'A', mock_hal_spi_get_tx_byte(0U));

    // 1 and 2 from sr_write('A')
    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(3U, &pin, &state));
    TEST_ASSERT_EQUAL_INT(HAL_PIN_LCD_EN, pin);
    TEST_ASSERT_EQUAL_INT(HAL_GPIO_HIGH, state);

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(4U, &pin, &state));
    TEST_ASSERT_EQUAL_INT(HAL_PIN_LCD_EN, pin);
    TEST_ASSERT_EQUAL_INT(HAL_GPIO_LOW, state);

    TEST_ASSERT_GREATER_OR_EQUAL_UINT32(WRITE_DELAY_US, mock_hal_timer_get_total_delay_us());
}

void test_lcd_driver_clear_sets_rs_low_sends_0x01_waits_for_clear_delay_and_pulses_en_high_then_low(void)
{
    lcd_clear();

    hal_gpio_pin_t pin;
    hal_gpio_state_t state;

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(0U, &pin, &state));
    TEST_ASSERT_EQUAL_INT(HAL_PIN_LCD_RS, pin);
    TEST_ASSERT_EQUAL_INT(HAL_GPIO_LOW, state);

    TEST_ASSERT_EQUAL_UINT8(1U, mock_hal_spi_get_tx_count());
    TEST_ASSERT_EQUAL_HEX8(CLEAR_CMD, mock_hal_spi_get_tx_byte(0U));

    // 1 and 2 from sr_write(0x01)
    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(3U, &pin, &state));
    TEST_ASSERT_EQUAL_INT(HAL_PIN_LCD_EN, pin);
    TEST_ASSERT_EQUAL_INT(HAL_GPIO_HIGH, state);

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(4U, &pin, &state));
    TEST_ASSERT_EQUAL_INT(HAL_PIN_LCD_EN, pin);
    TEST_ASSERT_EQUAL_INT(HAL_GPIO_LOW, state);

    TEST_ASSERT_GREATER_OR_EQUAL_UINT32(CLEAR_DELAY_US, mock_hal_timer_get_total_delay_us());
}

void test_lcd_driver_set_cursor_sends_ddram_address_for_row_0(void)
{
    lcd_set_cursor(0U, 2U);

    hal_gpio_pin_t pin;
    hal_gpio_state_t state;

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(0U, &pin, &state));
    TEST_ASSERT_EQUAL_INT(HAL_PIN_LCD_RS, pin);
    TEST_ASSERT_EQUAL_INT(HAL_GPIO_LOW, state);

    TEST_ASSERT_EQUAL_UINT8(1U, mock_hal_spi_get_tx_count());
    TEST_ASSERT_EQUAL_HEX8(0x80 + 2U, mock_hal_spi_get_tx_byte(0U));
}

void test_lcd_driver_set_cursor_sends_ddram_address_for_row_1(void)
{
    lcd_set_cursor(1U, 7U);

    hal_gpio_pin_t pin;
    hal_gpio_state_t state;

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(0U, &pin, &state));
    TEST_ASSERT_EQUAL_INT(HAL_PIN_LCD_RS, pin);
    TEST_ASSERT_EQUAL_INT(HAL_GPIO_LOW, state);

    TEST_ASSERT_EQUAL_UINT8(1U, mock_hal_spi_get_tx_count());
    TEST_ASSERT_EQUAL_HEX8(0xC0 + 7U, mock_hal_spi_get_tx_byte(0U));
}

void test_lcd_driver_set_cursor_ignores_out_of_bounds_coordinates(void)
{
    lcd_set_cursor(LCD_ROWS, 0U);
    lcd_set_cursor(0U, LCD_COLS);

    TEST_ASSERT_EQUAL_UINT8(0U, mock_hal_spi_get_tx_count());
    TEST_ASSERT_EQUAL_UINT8(0U, mock_hal_gpio_get_write_count());
}

void test_lcd_puts_transfers_each_character_with_rs_high(void)
{
    const char *str = "testing";
    uint8_t len = strlen(str);

    lcd_puts(str);

    hal_gpio_pin_t pin;
    hal_gpio_state_t state;

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(0U, &pin, &state));
    TEST_ASSERT_EQUAL_INT(HAL_PIN_LCD_RS, pin);
    TEST_ASSERT_EQUAL_INT(HAL_GPIO_HIGH, state);

    TEST_ASSERT_EQUAL_UINT8(len, mock_hal_spi_get_tx_count());

    for (uint8_t i = 0U; i < len; i++)
    {
        TEST_ASSERT_EQUAL_HEX8(*str++, mock_hal_spi_get_tx_byte(i));
    }
}

void test_lcd_puts_ignores_null_pointer(void)
{
    lcd_puts(NULL);

    TEST_ASSERT_EQUAL_UINT8(0U, mock_hal_gpio_get_write_count());
    TEST_ASSERT_EQUAL_UINT8(0U, mock_hal_spi_get_tx_count());
}

void test_lcd_driver_puts_truncates_strings_longer_than_lcd_cols(void)
{
    const char *str = "this is a longer testing string that should get truncated at LCD_COLS length";

    lcd_puts(str);

    hal_gpio_pin_t pin;
    hal_gpio_state_t state;

    TEST_ASSERT_TRUE(mock_hal_gpio_get_write_entry(0U, &pin, &state));
    TEST_ASSERT_EQUAL_INT(HAL_PIN_LCD_RS, pin);
    TEST_ASSERT_EQUAL_INT(HAL_GPIO_HIGH, state);

    TEST_ASSERT_EQUAL_UINT8(LCD_COLS, mock_hal_spi_get_tx_count());

    for (uint8_t i = 0U; i < LCD_COLS; i++)
    {
        TEST_ASSERT_EQUAL_HEX8(*str++, mock_hal_spi_get_tx_byte(i));
    }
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

    return UNITY_END();
}
