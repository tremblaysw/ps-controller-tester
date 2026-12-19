#include "hal_uart.h"
#include "hal_utils.h"
#include "board_config.h"


#define UART_OVERSAMPLE_NORMAL 16ul

void hal_uart_init(uint32_t baud)
{
    uint16_t ubrr = (uint16_t)((F_CPU / (UART_OVERSAMPLE_NORMAL * baud)) - 1ul);

    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)(ubrr & 0xFF);

    SET_BIT(UCSR0C, UCSZ01);
    SET_BIT(UCSR0C, UCSZ00);

    SET_BIT(UCSR0B, TXEN0);
}

void hal_uart_putc(char c)
{
    while (!READ_BIT(UCSR0A, UDRE0)) {}

    UDR0 = (uint8_t)c;
}

void hal_uart_puts(const char *str)
{
    if (!str) { return; }

    while (*str)
    {
        hal_uart_putc(*str++);
    }
}

static char convert_nibble_to_hex(uint8_t nibble)
{
    return nibble < 10 ? ('0' + nibble) : ('A' + nibble - 10);
}

void hal_uart_put_hex8(uint8_t val)
{
    uint8_t upper = (val >> 4) & 0x0F;
    uint8_t lower = val & 0x0F;

    hal_uart_puts("0x");
    hal_uart_putc(convert_nibble_to_hex(upper));
    hal_uart_putc(convert_nibble_to_hex(lower));
}
