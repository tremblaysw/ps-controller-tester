#include "ui_fsm.h"
#include "app_config.h"


#define RUMBLE_OFF    0u
#define RUMBLE_MAX_SM 1u
#define RUMBLE_MAX_LG 0xFFu

static ui_fsm_state_t state = { 0u };

static bool is_screen_valid_for_controller(ui_screen_t screen, psc_type_t type)
{
    if (screen == UI_SCREEN_WELCOME || screen == UI_SCREEN_DISCONNECTED || screen >= UI_SCREEN_COUNT) { return false; }

    switch (type)
    {
    case PSC_TYPE_DIGITAL:
    case PSC_TYPE_UNKNOWN:
    default:
        return screen == UI_SCREEN_INFO || screen == UI_SCREEN_BUTTONS;

    case PSC_TYPE_GUITAR_HERO:
        return screen != UI_SCREEN_PRESSURE && screen != UI_SCREEN_RUMBLE;

    case PSC_TYPE_DUALSHOCK1:
        return screen != UI_SCREEN_PRESSURE;

    case PSC_TYPE_DUALSHOCK2:
        return true;
    }
}

static void reset_subpage_and_rumble(void)
{
    state.sub_page = 0u;
    state.rumble_mode = UI_RUMBLE_MODE_OFF;
    state.rumble_small = RUMBLE_OFF;
    state.rumble_large = RUMBLE_OFF;
}

void ui_fsm_init(void)
{
    state = (ui_fsm_state_t){
        .active_screen = UI_SCREEN_WELCOME,
        .controller_type = PSC_TYPE_NONE,
        .sub_page = 0u,
        .rumble_mode = UI_RUMBLE_MODE_OFF,
        .rumble_small = RUMBLE_OFF,
        .rumble_large = RUMBLE_OFF,
        .welcome_elapsed_ms = 0u
    };
}

void ui_fsm_handle_tick(uint32_t elapsed_ms)
{
    if (state.active_screen == UI_SCREEN_WELCOME)
    {
        state.welcome_elapsed_ms += elapsed_ms;

        if (state.welcome_elapsed_ms >= WELCOME_SCREEN_DURATION_MS) { state.active_screen = UI_SCREEN_DISCONNECTED; }
    }
}


void ui_fsm_handle_input(ui_input_t input)
{
    if (state.active_screen == UI_SCREEN_DISCONNECTED || input >= UI_INPUT_COUNT) { return; }
    if (state.active_screen == UI_SCREEN_WELCOME)
    {
        state.active_screen = UI_SCREEN_DISCONNECTED;
        return;
    }

    if (input == UI_INPUT_SELECT)
    {
        if (state.active_screen == UI_SCREEN_PRESSURE)
        {
            state.sub_page = (state.sub_page + 1u) % UI_PRESSURE_PAGE_COUNT;
        }
        else if (state.active_screen == UI_SCREEN_RUMBLE)
        {
            state.rumble_mode = (state.rumble_mode + 1u) % UI_RUMBLE_MODE_COUNT;
            state.rumble_small = state.rumble_mode & UI_RUMBLE_MODE_SMALL ? RUMBLE_MAX_SM : RUMBLE_OFF;
            state.rumble_large = state.rumble_mode & UI_RUMBLE_MODE_LARGE ? RUMBLE_MAX_LG : RUMBLE_OFF;
        }
    }
    else
    {
        uint8_t step = input == UI_INPUT_DOWN ? 1u : UI_SCREEN_COUNT - 1u;
        ui_screen_t candidate = state.active_screen;

        for (uint8_t i = 0u; i < UI_SCREEN_COUNT; i++)
        {
            candidate = (candidate + step) % UI_SCREEN_COUNT;

            if (is_screen_valid_for_controller(candidate, state.controller_type)) { break; }
        }

        if (state.active_screen != candidate)
        {
            state.active_screen = candidate;
            reset_subpage_and_rumble();
        }
    }
}

void ui_fsm_handle_psc_state(const psc_state_t *psc_state)
{
    if (psc_state == NULL || !psc_state->is_connected)
    {
        if (state.active_screen != UI_SCREEN_WELCOME)
        {
            reset_subpage_and_rumble();
            state.controller_type = PSC_TYPE_NONE;
            state.active_screen = UI_SCREEN_DISCONNECTED;
        }
        return;
    }

    if (state.active_screen == UI_SCREEN_WELCOME || state.active_screen == UI_SCREEN_DISCONNECTED || psc_state->type != state.controller_type)
    {
        reset_subpage_and_rumble();
        state.controller_type = psc_state->type;
        state.active_screen = UI_SCREEN_INFO;
    }
}

const ui_fsm_state_t *ui_fsm_get_state(void)
{
    return &state;
}
