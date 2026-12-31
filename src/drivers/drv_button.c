#include "drv_button.h"
#include "app_config.h"
#include "hal_gpio.h"


typedef struct
{
    bool is_pressed_stable;
    uint8_t sample_counter;
    button_event_t pending_event;
} button_state_t;

static button_state_t up_state;
static button_state_t select_state;
static button_state_t down_state;

void button_init(void)
{
    up_state = (button_state_t){ false, 0u, BUTTON_EVENT_NONE };
    select_state = (button_state_t){ false, 0u, BUTTON_EVENT_NONE };
    down_state = (button_state_t){ false, 0u, BUTTON_EVENT_NONE };
}

static void update_button_state(bool is_pressed, button_state_t *state, button_event_t event)
{
    if (is_pressed != state->is_pressed_stable)
    {
        if (++state->sample_counter >= BUTTON_DEBOUNCE_SAMPLES)
        {
            state->sample_counter = 0u;
            state->is_pressed_stable = is_pressed;
            if (is_pressed)
            {
                state->pending_event = event;
            }
        }
    }
    else
    {
        state->sample_counter = 0u;
    }
}

void button_update(void)
{
    bool up_pressed = hal_gpio_read(HAL_PIN_BUTTON_UP) == HAL_GPIO_LOW;
    bool select_pressed = hal_gpio_read(HAL_PIN_BUTTON_SELECT) == HAL_GPIO_LOW;
    bool down_pressed = hal_gpio_read(HAL_PIN_BUTTON_DOWN) == HAL_GPIO_LOW;

    update_button_state(up_pressed, &up_state, BUTTON_EVENT_UP_PRESSED);
    update_button_state(select_pressed, &select_state, BUTTON_EVENT_SELECT_PRESSED);
    update_button_state(down_pressed, &down_state, BUTTON_EVENT_DOWN_PRESSED);
}

button_event_t button_get_event(void)
{
    button_event_t event = BUTTON_EVENT_NONE;

    if (up_state.pending_event != BUTTON_EVENT_NONE)
    {
        event = up_state.pending_event;
        up_state.pending_event = BUTTON_EVENT_NONE;
        return event;
    }

    if (select_state.pending_event != BUTTON_EVENT_NONE)
    {
        event = select_state.pending_event;
        select_state.pending_event = BUTTON_EVENT_NONE;
        return event;
    }

    if (down_state.pending_event != BUTTON_EVENT_NONE)
    {
        event = down_state.pending_event;
        down_state.pending_event = BUTTON_EVENT_NONE;
        return event;
    }

    return event;
}
