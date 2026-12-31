#ifndef HAL_GPIO_H
#define HAL_GPIO_H

#include "port.h"


typedef enum
{
    HAL_PIN_BUTTON_DOWN,
    HAL_PIN_BUTTON_SELECT,
    HAL_PIN_BUTTON_UP,
    HAL_PIN_LCD_EN,
    HAL_PIN_LCD_RS,
    HAL_PIN_PSC_ACK,
    HAL_PIN_PSC_ATT,
    HAL_PIN_SR_RCLK,
    HAL_PIN_COUNT
} hal_gpio_pin_t;

typedef enum
{
    HAL_GPIO_LOW = 0u,
    HAL_GPIO_HIGH = 1u
} hal_gpio_state_t;

void hal_gpio_init(void);
void hal_gpio_write(hal_gpio_pin_t pin, hal_gpio_state_t state);
hal_gpio_state_t hal_gpio_read(hal_gpio_pin_t pin);

#endif // HAL_GPIO_H
