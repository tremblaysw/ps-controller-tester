#include "app_config.h"
#include "mock_hal_gpio.h"
#include "mock_hal_spi.h"
#include "sr_74hc595_driver.h"
#include "unity.h"


void setUp(void)
{
    mock_hal_gpio_reset();
    mock_hal_spi_reset();
}

void tearDown(void)
{
}

#define TEST_BYTE 0xA5u

void test_sr_74hc595_driver_init_shifts_0x00_and_sets_rclk_pin_low(void)
{
    sr_init();

    TEST_ASSERT_EQUAL_INT(1u, mock_hal_spi_get_tx_count());
    TEST_ASSERT_EQUAL_INT(0x00u, mock_hal_spi_get_tx_byte(0u));
    TEST_ASSERT_EQUAL_INT(HAL_GPIO_LOW, hal_gpio_read(HAL_PIN_SR_RCLK));
}

void test_sr_74hc595_driver_write_configures_spi_msb_first_and_mode_0(void)
{
    sr_init();
    sr_write(TEST_BYTE);

    hal_spi_config_t actual_config = mock_hal_spi_get_last_config();
    TEST_ASSERT_EQUAL_INT(HAL_SPI_PRESCALER_4, actual_config.prescaler);
    TEST_ASSERT_EQUAL_INT(HAL_SPI_ORDER_MSB, actual_config.data_order);
    TEST_ASSERT_EQUAL_INT(HAL_SPI_MODE_0, actual_config.mode);
}

void test_sr_74hc595_driver_write_sends_byte_and_pulses_rclk_high_then_low(void)
{
    sr_init();
    mock_hal_gpio_reset();
    sr_write(TEST_BYTE);

    TEST_ASSERT_EQUAL_INT(2u, mock_hal_spi_get_tx_count());
    TEST_ASSERT_EQUAL_INT(TEST_BYTE, mock_hal_spi_get_tx_byte(1u));

    uint8_t gpio_write_count = mock_hal_gpio_get_write_count();
    TEST_ASSERT_EQUAL_INT(2u, gpio_write_count);

    hal_gpio_pin_t pin;
    hal_gpio_state_t state;

    mock_hal_gpio_get_write_entry(0u, &pin, &state);
    TEST_ASSERT_EQUAL_INT(HAL_PIN_SR_RCLK, pin);
    TEST_ASSERT_EQUAL_INT(HAL_GPIO_HIGH, state);

    mock_hal_gpio_get_write_entry(1u, &pin, &state);
    TEST_ASSERT_EQUAL_INT(HAL_PIN_SR_RCLK, pin);
    TEST_ASSERT_EQUAL_INT(HAL_GPIO_LOW, state);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_sr_74hc595_driver_init_shifts_0x00_and_sets_rclk_pin_low);
    RUN_TEST(test_sr_74hc595_driver_write_configures_spi_msb_first_and_mode_0);
    RUN_TEST(test_sr_74hc595_driver_write_sends_byte_and_pulses_rclk_high_then_low);

    return UNITY_END();
}
