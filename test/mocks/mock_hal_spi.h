#ifndef MOCK_HAL_SPI_H
#define MOCK_HAL_SPI_H

#include "hal_spi.h"


void mock_hal_spi_reset(void);

hal_spi_config_t mock_hal_spi_get_last_config(void);

uint8_t mock_hal_spi_get_tx_count(void);
uint8_t mock_hal_spi_get_tx_byte(uint8_t index);

void mock_hal_spi_set_rx_data(const uint8_t *data, uint8_t len);

#endif // MOCK_HAL_SPI_H
