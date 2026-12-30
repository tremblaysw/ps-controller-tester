#ifndef MOCK_HAL_TIMER_H
#define MOCK_HAL_TIMER_H

#include "hal_timer.h"


void mock_hal_timer_reset(void);
void mock_hal_timer_advance_ms(uint32_t ms);
uint32_t mock_hal_timer_get_total_delay_us(void);
bool mock_hal_timer_was_init_called(void);

#endif // MOCK_HAL_TIMER_H
