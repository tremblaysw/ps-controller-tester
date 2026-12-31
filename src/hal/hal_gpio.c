#include "hal_gpio.h"
#include "board_config.h"
#include "hal_utils.h"


void hal_gpio_init(void)
{
    // outputs
    SET_BIT(SR_DDR, SR_RCLK_PIN);
    SET_BIT(PSC_DDR, PSC_ATT_PIN);
    SET_BIT(LCD_DDR, LCD_EN_PIN);
    SET_BIT(LCD_DDR, LCD_RS_PIN);

    UNSET_BIT(SR_PORT, SR_RCLK_PIN);
    SET_BIT(PSC_PORT, PSC_ATT_PIN);
    UNSET_BIT(LCD_PORT, LCD_EN_PIN);
    UNSET_BIT(LCD_PORT, LCD_RS_PIN);

    // inputs
    UNSET_BIT(BUTTON_DDR, BUTTON_UP_PIN);
    UNSET_BIT(BUTTON_DDR, BUTTON_SEL_PIN);
    UNSET_BIT(BUTTON_DDR, BUTTON_DN_PIN);
    UNSET_BIT(PSC_DDR, PSC_ACK_PIN);

    SET_BIT(BUTTON_PORT, BUTTON_UP_PIN);
    SET_BIT(BUTTON_PORT, BUTTON_SEL_PIN);
    SET_BIT(BUTTON_PORT, BUTTON_DN_PIN);
    UNSET_BIT(PSC_PORT, PSC_ACK_PIN);
}

void hal_gpio_write(hal_gpio_pin_t pin, hal_gpio_state_t state)
{
    switch (pin)
    {
    case HAL_PIN_LCD_EN:
        WRITE_BIT(LCD_PORT, LCD_EN_PIN, state);
        break;
    case HAL_PIN_LCD_RS:
        WRITE_BIT(LCD_PORT, LCD_RS_PIN, state);
        break;
    case HAL_PIN_PSC_ATT:
        WRITE_BIT(PSC_PORT, PSC_ATT_PIN, state);
        break;
    case HAL_PIN_SR_RCLK:
        WRITE_BIT(SR_PORT, SR_RCLK_PIN, state);
        break;
    default:
        break;
    }
}

hal_gpio_state_t hal_gpio_read(hal_gpio_pin_t pin)
{
    switch (pin)
    {
    case HAL_PIN_BUTTON_UP:
        return READ_BIT(BUTTON_PIN, BUTTON_UP_PIN) ? HAL_GPIO_HIGH : HAL_GPIO_LOW;
    case HAL_PIN_BUTTON_SELECT:
        return READ_BIT(BUTTON_PIN, BUTTON_SEL_PIN) ? HAL_GPIO_HIGH : HAL_GPIO_LOW;
    case HAL_PIN_BUTTON_DOWN:
        return READ_BIT(BUTTON_PIN, BUTTON_DN_PIN) ? HAL_GPIO_HIGH : HAL_GPIO_LOW;
    case HAL_PIN_PSC_ACK:
        return READ_BIT(PSC_PIN, PSC_ACK_PIN) ? HAL_GPIO_HIGH : HAL_GPIO_LOW;
    default:
        return HAL_GPIO_LOW;
    }
}
