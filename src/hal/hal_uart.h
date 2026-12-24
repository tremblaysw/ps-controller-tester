#ifndef HAL_UART_H
#define HAL_UART_H


#include "port.h"

void hal_uart_init(uint32_t baud);
void hal_uart_putc(char c);
void hal_uart_puts(const char *str);
void hal_uart_put_hex8(uint8_t val);

#endif // HAL_UART_H
