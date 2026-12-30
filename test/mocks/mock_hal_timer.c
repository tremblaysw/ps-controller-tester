#include "mock_hal_timer.h"


static uint32_t current_ms = 0u;
static uint32_t total_delay_us = 0u;
static bool was_init_called;

void hal_timer_init(void)
{
    was_init_called = true;
}

uint32_t hal_timer_get_ms(void)
{
    return current_ms;
}

void hal_timer_delay_us(uint16_t us)
{
    total_delay_us += us;
}

void mock_hal_timer_reset(void)
{
    current_ms = 0u;
    total_delay_us = 0u;
    was_init_called = false;
}

void mock_hal_timer_advance_ms(uint32_t ms)
{
    current_ms += ms;
}

uint32_t mock_hal_timer_get_total_delay_us(void)
{
    return total_delay_us;
}

bool mock_hal_timer_was_init_called(void)
{
    return was_init_called;
}
