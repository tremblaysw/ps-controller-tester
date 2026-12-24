#include "hal_spi.h"
#include "board_config.h"
#include "hal_utils.h"


void hal_spi_init(void)
{
    SET_BIT(SPI_DDR, SPI_SS_PIN);
    SET_BIT(SPI_DDR, SPI_MOSI_PIN);
    UNSET_BIT(SPI_DDR, SPI_MISO_PIN);
    SET_BIT(SPI_DDR, SPI_SCK_PIN);

    SET_BIT(SPCR, MSTR);
    SET_BIT(SPCR, SPE);
}

void hal_spi_configure(const hal_spi_config_t *config)
{
    if (!config) { return; }

    WRITE_BIT(SPCR, SPR0, config->prescaler & 0x1u);
    WRITE_BIT(SPCR, SPR1, (config->prescaler >> 1u) & 0x1u);
    WRITE_BIT(SPSR, SPI2X, (config->prescaler >> 2u) & 0x1u);

    WRITE_BIT(SPCR, DORD, config->data_order);

    WRITE_BIT(SPCR, CPHA, config->mode & 0x1u);
    WRITE_BIT(SPCR, CPOL, (config->mode >> 1u) & 0x1u);
}

uint8_t hal_spi_transfer(uint8_t tx_byte)
{
    SPDR = tx_byte;
    while (!(READ_BIT(SPSR, SPIF))) {}

    return SPDR;
}
