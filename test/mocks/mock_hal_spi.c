#include "mock_hal_spi.h"


#define MOCK_SPI_BUFFER_SIZE 32u

static uint8_t tx_buffer[MOCK_SPI_BUFFER_SIZE] = { 0u };
static uint8_t tx_count = 0u;

static uint8_t rx_buffer[MOCK_SPI_BUFFER_SIZE] = { 0u };
static uint8_t rx_count = 0u;
static uint8_t rx_index = 0u;

static hal_spi_config_t last_config = { 0u };


void hal_spi_init(void)
{
}

void hal_spi_configure(const hal_spi_config_t *config)
{
    if (!config) { return; }

    last_config = *config;
}

uint8_t hal_spi_transfer(uint8_t tx_byte)
{
    if (tx_count < MOCK_SPI_BUFFER_SIZE)
    {
        tx_buffer[tx_count++] = tx_byte;
    }

    uint8_t rx_byte = 0x00u;
    if (rx_count)
    {
        rx_byte = rx_buffer[rx_index++];
        rx_index %= rx_count;
    }

    return rx_byte;
}

void mock_hal_spi_reset(void)
{
    tx_count = 0u;

    rx_count = 0u;
    rx_index = 0u;

    last_config = (hal_spi_config_t){
        .prescaler = HAL_SPI_PRESCALER_16,
        .data_order = HAL_SPI_ORDER_LSB,
        .mode = HAL_SPI_MODE_1
    };
}

hal_spi_config_t mock_hal_spi_get_last_config(void)
{
    return last_config;
}

uint8_t mock_hal_spi_get_tx_count(void)
{
    return tx_count;
}

uint8_t mock_hal_spi_get_tx_byte(uint8_t index)
{
    return index >= tx_count ? 0x00u : tx_buffer[index];
}

void mock_hal_spi_set_rx_data(const uint8_t *data, uint8_t len)
{
    if (!data || len == 0u) { return; }

    uint8_t copy_len = len > MOCK_SPI_BUFFER_SIZE ? MOCK_SPI_BUFFER_SIZE : len;

    rx_count = copy_len;
    rx_index = 0u;

    for (uint8_t i = 0u; i < copy_len; i++)
    {
        rx_buffer[i] = data[i];
    }
}
