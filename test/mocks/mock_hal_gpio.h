#ifndef MOCK_HAL_GPIO_H
#define MOCK_HAL_GPIO_H

#include "hal_gpio.h"


void mock_hal_gpio_reset(void);
void mock_hal_gpio_set_pin(hal_gpio_pin_t pin, hal_gpio_state_t state);
uint8_t mock_hal_gpio_get_write_count(void);
bool mock_hal_gpio_get_write_entry(uint8_t index, hal_gpio_pin_t *out_pin, hal_gpio_state_t *out_state);

#endif // MOCK_HAL_GPIO_H
