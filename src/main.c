#include "hal_uart.h"
#include "hal_timer.h"
#include "hal_gpio.h"


int main(void)
{
    hal_gpio_init();
    hal_uart_init(38400);
    hal_timer_init();

    uint32_t last_time_ms = hal_timer_get_ms();
    uint32_t current_time_ms = 0UL;
    uint16_t seconds_passed = 0U;

    hal_gpio_state_t dn_state = hal_gpio_read(HAL_PIN_BTN_DN);
    hal_gpio_state_t dn_last_state = dn_state;
    hal_gpio_state_t sel_state = hal_gpio_read(HAL_PIN_BTN_SEL);
    hal_gpio_state_t sel_last_state = sel_state;
    hal_gpio_state_t up_state = hal_gpio_read(HAL_PIN_BTN_UP);
    hal_gpio_state_t up_last_state = up_state;


    while (1)
    {
        current_time_ms = hal_timer_get_ms();

        if (current_time_ms - last_time_ms > 1000)
        {
            last_time_ms = current_time_ms;
            seconds_passed++;

            hal_uart_puts("one second later...\r\n");
            hal_uart_put_hex8((uint8_t)(seconds_passed & 0xFF));
            hal_uart_puts("\r\n");
        }

        dn_state = hal_gpio_read(HAL_PIN_BTN_DN);
        sel_state = hal_gpio_read(HAL_PIN_BTN_SEL);
        up_state = hal_gpio_read(HAL_PIN_BTN_UP);

        if (dn_state != dn_last_state)
        {
            dn_last_state = dn_state;
            hal_uart_puts(dn_state ? "down released\r\n" : "down pressed\r\n");
        }

        if (sel_state != sel_last_state)
        {
            sel_last_state = sel_state;
            hal_uart_puts(sel_state ? "select released\r\n" : "select pressed\r\n");
        }

        if (up_state != up_last_state)
        {
            up_last_state = up_state;
            hal_uart_puts(up_state ? "up released\r\n" : "up pressed\r\n");
        }
    }

    return 0;
}
