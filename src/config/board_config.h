#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

#include "port.h"


#ifndef __AVR__
#error "board_config.h is target-specific and must not be included in host builds."
#endif //__AVR__

#ifndef F_CPU
#define F_CPU 8000000ul
#endif //F_CPU

#define SPI_PORT PORTB
#define SPI_DDR DDRB
#define SPI_SS_PIN PB2
#define SPI_MOSI_PIN PB3
#define SPI_MISO_PIN PB4
#define SPI_SCK_PIN PB5

#define SR_PORT PORTB
#define SR_DDR DDRB
#define SR_RCLK_PIN PB0

#define PSC_PORT PORTB
#define PSC_PIN PINB
#define PSC_DDR DDRB
#define PSC_ACK_PIN PB1
#define PSC_ATT_PIN PB2

#define LCD_PORT PORTD
#define LCD_DDR DDRD
#define LCD_RS_PIN PD6
#define LCD_EN_PIN PD7

#define UART_PORT PORTD
#define UART_DDR DDRD
#define UART_RX_PIN PD0
#define UART_TX_PIN PD1

#define BUTTON_PORT PORTD
#define BUTTON_PIN PIND
#define BUTTON_DDR DDRD
#define BUTTON_UP_PIN PD2
#define BUTTON_SEL_PIN PD3
#define BUTTON_DN_PIN PD4

#endif //BOARD_CONFIG_H
