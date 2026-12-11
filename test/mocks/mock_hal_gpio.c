#include "mock_hal_gpio.h"

static hal_gpio_state_t pin_states[HAL_PIN_COUNT];

void hal_gpio_init(void)
{
    for (uint8_t i = 0; i < HAL_PIN_COUNT; i++)
    {
        pin_states[i] = HAL_GPIO_HIGH;
    }
}

void hal_gpio_write(hal_gpio_pin_t pin, hal_gpio_state_t state)
{
    if (pin < HAL_PIN_COUNT)
    {
        pin_states[pin] = state;
    }
}

hal_gpio_state_t hal_gpio_read(hal_gpio_pin_t pin)
{
    if (pin < HAL_PIN_COUNT)
    {
        return pin_states[pin];
    }

    return HAL_GPIO_LOW;
}

void mock_hal_gpio_set_pin(hal_gpio_pin_t pin, hal_gpio_state_t state)
{
    if (pin < HAL_PIN_COUNT)
    {
        pin_states[pin] = state;
    }
}
