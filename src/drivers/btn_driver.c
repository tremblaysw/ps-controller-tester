#include "btn_driver.h"
#include "app_config.h"
#include "hal_gpio.h"


typedef struct
{
    bool is_pressed_stable;
    uint8_t sample_counter;
    btn_event_t pending_event;
} btn_state_t;

static btn_state_t up_btn_state;
static btn_state_t sel_btn_state;
static btn_state_t dn_btn_state;

void btn_driver_init(void)
{
    up_btn_state = (btn_state_t){ false, 0u, BTN_EVENT_NONE };
    sel_btn_state = (btn_state_t){ false, 0u, BTN_EVENT_NONE };
    dn_btn_state = (btn_state_t){ false, 0u, BTN_EVENT_NONE };
}

static void update_btn_state(bool is_pressed, btn_state_t *state, btn_event_t pressed_event)
{
    if (is_pressed != state->is_pressed_stable)
    {
        if (++state->sample_counter >= BTN_DEBOUNCE_SAMPLES)
        {
            state->sample_counter = 0u;
            state->is_pressed_stable = is_pressed;
            if (is_pressed)
            {
                state->pending_event = pressed_event;
            }
        }
    }
    else
    {
        state->sample_counter = 0u;
    }
}

void btn_driver_update(void)
{
    bool up_pressed = hal_gpio_read(HAL_PIN_BTN_UP) == HAL_GPIO_LOW;
    bool sel_pressed = hal_gpio_read(HAL_PIN_BTN_SEL) == HAL_GPIO_LOW;
    bool dn_pressed = hal_gpio_read(HAL_PIN_BTN_DN) == HAL_GPIO_LOW;

    update_btn_state(up_pressed, &up_btn_state, BTN_EVENT_UP_PRESSED);
    update_btn_state(sel_pressed, &sel_btn_state, BTN_EVENT_SEL_PRESSED);
    update_btn_state(dn_pressed, &dn_btn_state, BTN_EVENT_DN_PRESSED);
}

btn_event_t btn_driver_get_event(void)
{
    btn_event_t btn_event = BTN_EVENT_NONE;

    if (up_btn_state.pending_event != BTN_EVENT_NONE)
    {
        btn_event = up_btn_state.pending_event;
        up_btn_state.pending_event = BTN_EVENT_NONE;
        return btn_event;
    }

    if (sel_btn_state.pending_event != BTN_EVENT_NONE)
    {
        btn_event = sel_btn_state.pending_event;
        sel_btn_state.pending_event = BTN_EVENT_NONE;
        return btn_event;
    }

    if (dn_btn_state.pending_event != BTN_EVENT_NONE)
    {
        btn_event = dn_btn_state.pending_event;
        dn_btn_state.pending_event = BTN_EVENT_NONE;
        return btn_event;
    }

    return btn_event;
}
