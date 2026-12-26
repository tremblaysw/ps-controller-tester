#include "hal_uart.h"
#include "board_config.h"
#include "hal_utils.h"


#define UART_OVERSAMPLE_NORMAL 16ul

void hal_uart_init(uint32_t baud)
{
    uint16_t ubrr = (uint16_t)((F_CPU / (UART_OVERSAMPLE_NORMAL * baud)) - 1ul);

    UBRR0H = (uint8_t)(ubrr >> 8u);
    UBRR0L = (uint8_t)(ubrr & 0xFFu);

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
    return nibble < 10u ? (uint8_t)('0' + nibble) : ('A' + nibble - 10u);
}

void hal_uart_put_hex8(uint8_t val)
{
    uint8_t upper = (val >> 4u) & 0x0Fu;
    uint8_t lower = val & 0x0Fu;

    hal_uart_puts("0x");
    hal_uart_putc(convert_nibble_to_hex(upper));
    hal_uart_putc(convert_nibble_to_hex(lower));
}
