#ifndef UI_FSM_H
#define UI_FSM_H

#include "btn_driver.h"
#include "port.h"
#include "psc_driver.h"


#define UI_PRESSURE_PAGE_COUNT 3u

typedef enum
{
    UI_SCREEN_WELCOME = 0u,
    UI_SCREEN_DISCONNECTED,
    UI_SCREEN_INFO,
    UI_SCREEN_BUTTONS,
    UI_SCREEN_STICKS,
    UI_SCREEN_PRESSURE,
    UI_SCREEN_RUMBLE,
    UI_SCREEN_COUNT
} ui_screen_t;

typedef enum
{
    UI_RUMBLE_MODE_OFF = 0x00u,
    UI_RUMBLE_MODE_SMALL = 0x01u,
    UI_RUMBLE_MODE_LARGE = 0x02u,
    UI_RUMBLE_MODE_BOTH = (UI_RUMBLE_MODE_SMALL | UI_RUMBLE_MODE_LARGE),
    UI_RUMBLE_MODE_COUNT
} ui_rumble_mode_t;

typedef enum
{
    UI_INPUT_UP = 0u,
    UI_INPUT_DOWN,
    UI_INPUT_SELECT,
    UI_INPUT_COUNT
} ui_input_t;

typedef struct
{
    ui_screen_t active_screen;
    psc_type_t controller_type;
    uint8_t sub_page;
    ui_rumble_mode_t rumble_mode;
    uint8_t rumble_small;
    uint8_t rumble_large;
    uint32_t welcome_elapsed_ms;
} ui_fsm_state_t;

void ui_fsm_init(void);
void ui_fsm_handle_tick(uint32_t elapsed_ms);
void ui_fsm_handle_input(ui_input_t input);
void ui_fsm_handle_psc_state(const psc_state_t *psc_state);
const ui_fsm_state_t *ui_fsm_get_state(void);

#endif // UI_FSM_H
