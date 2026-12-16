#include "hal_gpio.h"
#include "hal_utils.h"
#include "board_config.h"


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
    UNSET_BIT(BTN_DDR, BTN_UP_PIN);
    UNSET_BIT(BTN_DDR, BTN_SEL_PIN);
    UNSET_BIT(BTN_DDR, BTN_DN_PIN);
    UNSET_BIT(PSC_DDR, PSC_ACK_PIN);

    SET_BIT(BTN_PORT, BTN_UP_PIN);
    SET_BIT(BTN_PORT, BTN_SEL_PIN);
    SET_BIT(BTN_PORT, BTN_DN_PIN);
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
        case HAL_PIN_BTN_UP:
            return READ_BIT(BTN_PIN, BTN_UP_PIN) ? HAL_GPIO_HIGH : HAL_GPIO_LOW;
        case HAL_PIN_BTN_SEL:
            return READ_BIT(BTN_PIN, BTN_SEL_PIN) ? HAL_GPIO_HIGH : HAL_GPIO_LOW;
        case HAL_PIN_BTN_DN:
            return READ_BIT(BTN_PIN, BTN_DN_PIN) ? HAL_GPIO_HIGH : HAL_GPIO_LOW;
        case HAL_PIN_PSC_ACK:
            return READ_BIT(PSC_PIN, PSC_ACK_PIN) ? HAL_GPIO_HIGH : HAL_GPIO_LOW;
        default:
            return HAL_GPIO_LOW;
    }
}
