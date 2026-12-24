#include "hal_timer.h"
#include "board_config.h"
#include "hal_utils.h"

#include <avr/interrupt.h>
#include <util/atomic.h>
#include <util/delay.h>


static volatile uint32_t sys_ticks_ms = 0u;

ISR(TIMER0_COMPA_vect)
{
    sys_ticks_ms++;
}

void hal_timer_init(void)
{
    SET_BIT(TCCR0A, WGM01);
    SET_BIT(TCCR0B, CS00);
    SET_BIT(TCCR0B, CS01);

    OCR0A = ((F_CPU / 64ul) / 1000ul) - 1ul;

    SET_BIT(TIMSK0, OCIE0A);
    sei();
}

uint32_t hal_timer_get_ms(void)
{
    uint32_t ticks;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        ticks = sys_ticks_ms;
    }

    return ticks;
}

void hal_timer_delay_us(uint16_t us)
{
    while (us--)
    {
        _delay_us(1u);
    }
}
