#include "mock_hal_gpio.h"


#define MOCK_GPIO_LOG_SIZE 64u

static uint8_t log_count = 0u;
static struct
{
    hal_gpio_pin_t pin;
    hal_gpio_state_t state;
} mock_gpio_write_log[MOCK_GPIO_LOG_SIZE];

static hal_gpio_state_t pin_states[HAL_PIN_COUNT];

void hal_gpio_init(void)
{
    for (uint8_t i = 0u; i < HAL_PIN_COUNT; i++)
    {
        pin_states[i] = HAL_GPIO_HIGH;
    }
}

void hal_gpio_write(hal_gpio_pin_t pin, hal_gpio_state_t state)
{
    if (pin < HAL_PIN_COUNT)
    {
        pin_states[pin] = state;

        if (log_count < MOCK_GPIO_LOG_SIZE)
        {
            mock_gpio_write_log[log_count].pin = pin;
            mock_gpio_write_log[log_count].state = state;
            log_count++;
        }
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

void mock_hal_gpio_reset(void)
{
    log_count = 0u;
    hal_gpio_init();
}

void mock_hal_gpio_set_pin(hal_gpio_pin_t pin, hal_gpio_state_t state)
{
    if (pin < HAL_PIN_COUNT)
    {
        pin_states[pin] = state;
    }
}

uint8_t mock_hal_gpio_get_write_count(void)
{
    return log_count;
}

bool mock_hal_gpio_get_write_entry(uint8_t index, hal_gpio_pin_t *out_pin, hal_gpio_state_t *out_state)
{
    if (index >= log_count || !out_pin || !out_state) { return false; }

    *out_pin = mock_gpio_write_log[index].pin;
    *out_state = mock_gpio_write_log[index].state;
    return true;
}
