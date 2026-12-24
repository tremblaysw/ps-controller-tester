#include "sr_74hc595_driver.h"
#include "hal_gpio.h"
#include "hal_spi.h"


static const hal_spi_config_t spi_config = {
    .prescaler = HAL_SPI_PRESCALER_4,
    .data_order = HAL_SPI_ORDER_MSB,
    .mode = HAL_SPI_MODE_0
};

void sr_init(void)
{
    hal_gpio_write(HAL_PIN_SR_RCLK, HAL_GPIO_LOW);
    sr_write(0x00u);
}

void sr_write(uint8_t data)
{
    hal_spi_configure(&spi_config);
    hal_spi_transfer(data);
    hal_gpio_write(HAL_PIN_SR_RCLK, HAL_GPIO_HIGH);
    hal_gpio_write(HAL_PIN_SR_RCLK, HAL_GPIO_LOW);
}
