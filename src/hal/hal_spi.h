#ifndef HAL_SPI_H
#define HAL_SPI_H

#include "port.h"


typedef enum
{
    HAL_SPI_PRESCALER_4 = 0x0u,
    HAL_SPI_PRESCALER_16 = 0x1u,
    HAL_SPI_PRESCALER_64 = 0x2u,
    HAL_SPI_PRESCALER_128 = 0x3u,
    HAL_SPI_PRESCALER_2 = 0x4u,
    HAL_SPI_PRESCALER_8 = 0x5u,
    HAL_SPI_PRESCALER_32 = 0x6u
} hal_spi_prescaler_t;

typedef enum
{
    HAL_SPI_ORDER_MSB = 0u,
    HAL_SPI_ORDER_LSB = 1u
} hal_spi_data_order_t;

typedef enum
{
    HAL_SPI_MODE_0 = 0x0u,
    HAL_SPI_MODE_1 = 0x1u,
    HAL_SPI_MODE_2 = 0x2u,
    HAL_SPI_MODE_3 = 0x3u
} hal_spi_mode_t;

typedef struct
{
    hal_spi_prescaler_t prescaler;
    hal_spi_data_order_t data_order;
    hal_spi_mode_t mode;
} hal_spi_config_t;

void hal_spi_init(void);
void hal_spi_configure(const hal_spi_config_t *config);
uint8_t hal_spi_transfer(uint8_t tx_byte);

#endif // HAL_SPI_H
