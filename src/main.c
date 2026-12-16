#include "hal_gpio.h"
#include "hal_spi.h"
#include "hal_timer.h"
#include "hal_uart.h"

#include "btn_driver.h"
#include "lcd_hd44780_driver.h"
#include "sr_74hc595_driver.h"

#include "app_config.h"


int main(void)
{
    hal_gpio_init();
    hal_timer_init();
    hal_spi_init();
    hal_uart_init(38400);

    btn_driver_init();
    lcd_init();

    lcd_set_cursor(0U, 0U);
    lcd_puts("PSC Tester");

    lcd_set_cursor(1U, 0U);
    lcd_puts("Ready!");

    uint32_t last_btn_tick = 0U;

    while (1)
    {
        uint32_t now = hal_timer_get_ms();

        if (now - last_btn_tick >= BTN_POLL_INTERVAL_MS)
        {
            last_btn_tick = now;
            btn_driver_update();

            btn_event_t event = btn_driver_get_event();

            if (event != BTN_EVENT_NONE)
            {
                lcd_set_cursor(1U, 0U);
                switch(event)
                {
                    case BTN_EVENT_UP_PRESSED:
                        lcd_puts("UP Pressed      ");
                        hal_uart_puts("UP Pressed\r\n");
                        break;
                    case BTN_EVENT_SEL_PRESSED:
                        lcd_puts("SEL Pressed     ");
                        hal_uart_puts("SEL Pressed\r\n");
                        break;
                    case BTN_EVENT_DN_PRESSED:
                        lcd_puts("DN Pressed      ");
                        hal_uart_puts("DN Pressed\r\n");
                        break;
                    default:
                        break;
                }
            }
        }
    }

    return 0;
}
