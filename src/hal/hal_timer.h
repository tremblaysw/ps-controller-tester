#ifndef HAL_TIMER_H
#define HAL_TIMER_H

#include "port.h"


void hal_timer_init(void);
uint32_t hal_timer_get_ms(void);
void hal_timer_delay_us(uint16_t us);

#endif // HAL_TIMER_H
