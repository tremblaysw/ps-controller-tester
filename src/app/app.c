#include "app.h"
#include "app_config.h"
#include "btn_driver.h"
#include "hal_timer.h"
#include "lcd_hd44780_driver.h"
#include "port.h"
#include "psc_driver.h"
#include "ui_fsm.h"
#include "ui_view.h"


static uint32_t last_tick_ms;
static uint32_t last_btn_poll_ms;
static uint32_t last_psc_poll_ms;
static uint32_t last_lcd_refresh_ms;

void app_init(void)
{
    btn_driver_init();
    psc_init();
    lcd_init();
    ui_fsm_init();
    ui_view_init();

    ui_view_render(ui_fsm_get_state(), psc_get_state());

    last_tick_ms = hal_timer_get_ms();
    last_btn_poll_ms = last_tick_ms;
    last_psc_poll_ms = last_tick_ms;
    last_lcd_refresh_ms = last_tick_ms;
}

void app_update(void)
{
    uint32_t now_ms = hal_timer_get_ms();
    uint32_t delta_time_ms = now_ms - last_tick_ms;
    last_tick_ms = now_ms;

    ui_fsm_handle_tick(delta_time_ms);

    if ((now_ms - last_btn_poll_ms) >= BTN_POLL_INTERVAL_MS)
    {
        last_btn_poll_ms = now_ms;
        btn_driver_update();

        btn_event_t btn_event;
        while ((btn_event = btn_driver_get_event()) != BTN_EVENT_NONE)
        {
            switch (btn_event)
            {
            case BTN_EVENT_UP_PRESSED:
                ui_fsm_handle_input(UI_INPUT_UP);
                break;
            case BTN_EVENT_SEL_PRESSED:
                ui_fsm_handle_input(UI_INPUT_SELECT);
                break;
            case BTN_EVENT_DN_PRESSED:
                ui_fsm_handle_input(UI_INPUT_DOWN);
                break;
            default:
                break;
            }
        }
    }

    if ((now_ms - last_psc_poll_ms) >= PSC_POLL_INTERVAL_MS)
    {
        last_psc_poll_ms = now_ms;
        const ui_fsm_state_t *ui_state = ui_fsm_get_state();

        psc_set_rumble(ui_state->rumble_small, ui_state->rumble_large);
        psc_update();

        ui_fsm_handle_psc_state(psc_get_state());
    }

    if ((now_ms - last_lcd_refresh_ms) >= LCD_REFRESH_INTERVAL_MS)
    {
        last_lcd_refresh_ms = now_ms;
        ui_view_render(ui_fsm_get_state(), psc_get_state());
    }
}
