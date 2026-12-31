#include "app_config.h"
#include "psc_driver.h"
#include "ui_fsm.h"
#include "unity.h"


#define ARRAY_LEN(arr) ((uint8_t)(sizeof(arr) / sizeof((arr)[0u])))

void setUp(void)
{
    ui_fsm_init();
}

void tearDown(void)
{
}

static psc_state_t make_connected_psc_state(psc_type_t type)
{
    return (psc_state_t){
        .is_connected = true,
        .type = type
    };
}

static void connect_controller(psc_type_t type)
{
    psc_state_t psc = make_connected_psc_state(type);
    ui_fsm_handle_psc_state(&psc);
}

static ui_fsm_state_t make_disconnected_ui_state(void)
{
    return (ui_fsm_state_t){
        .active_screen = UI_SCREEN_DISCONNECTED,
        .controller_type = PSC_TYPE_NONE,
        .sub_page = 0u,
        .rumble_mode = UI_RUMBLE_MODE_OFF,
        .rumble_small = 0u,
        .rumble_large = 0u
    };
}

static void assert_ui_state(ui_fsm_state_t expected, const ui_fsm_state_t *actual)
{
    TEST_ASSERT_NOT_NULL(actual);
    TEST_ASSERT_EQUAL_UINT8(expected.active_screen, actual->active_screen);
    TEST_ASSERT_EQUAL_UINT8(expected.controller_type, actual->controller_type);
    TEST_ASSERT_EQUAL_UINT8(expected.sub_page, actual->sub_page);
    TEST_ASSERT_EQUAL_UINT8(expected.rumble_mode, actual->rumble_mode);
    TEST_ASSERT_EQUAL_UINT8(expected.rumble_small, actual->rumble_small);
    TEST_ASSERT_EQUAL_UINT8(expected.rumble_large, actual->rumble_large);
}

static void assert_ui_state_disconnected(const ui_fsm_state_t *actual)
{
    assert_ui_state(make_disconnected_ui_state(), actual);
}

static void assert_cycle_screens(const ui_screen_t *expected_screens, uint8_t screen_count)
{
    for (uint8_t i = 0u; i < screen_count; i++)
    {
        const ui_fsm_state_t *state = ui_fsm_get_state();
        TEST_ASSERT_NOT_NULL(state);
        TEST_ASSERT_EQUAL_UINT8(expected_screens[i], state->active_screen);
        ui_fsm_handle_input(UI_INPUT_DOWN);
    }

    const ui_fsm_state_t *state = ui_fsm_get_state();
    TEST_ASSERT_NOT_NULL(state);
    TEST_ASSERT_EQUAL_UINT8(expected_screens[0u], state->active_screen);
}

static void assert_cycle_screen_back(ui_screen_t expected_screen)
{
    const ui_fsm_state_t *initial = ui_fsm_get_state();
    TEST_ASSERT_NOT_NULL(initial);
    TEST_ASSERT_EQUAL_UINT8(UI_SCREEN_INFO, initial->active_screen);

    ui_fsm_handle_input(UI_INPUT_UP);

    const ui_fsm_state_t *state = ui_fsm_get_state();
    TEST_ASSERT_NOT_NULL(state);
    TEST_ASSERT_EQUAL_UINT8(expected_screen, state->active_screen);
}

static void navigate_to_screen(ui_screen_t target_screen)
{
    for (uint8_t i = 0u; i < UI_SCREEN_COUNT; i++)
    {
        const ui_fsm_state_t *state = ui_fsm_get_state();
        TEST_ASSERT_NOT_NULL(state);

        if (state->active_screen == target_screen) { return; }

        ui_fsm_handle_input(UI_INPUT_DOWN);
    }

    TEST_FAIL_MESSAGE("Target screen was not reachable");
}


void test_ui_fsm_init_starts_in_welcome_state_with_rumble_off(void)
{
    ui_fsm_init();

    const ui_fsm_state_t *state = ui_fsm_get_state();

    ui_fsm_state_t expected = make_disconnected_ui_state();
    expected.active_screen = UI_SCREEN_WELCOME;

    assert_ui_state(expected, state);
}

void test_ui_fsm_transitions_to_info_screen_when_controller_connects(void)
{
    psc_state_t psc = make_connected_psc_state(PSC_TYPE_DIGITAL);
    ui_fsm_handle_psc_state(&psc);

    ui_fsm_state_t expected = make_disconnected_ui_state();
    expected.active_screen = UI_SCREEN_INFO;
    expected.controller_type = PSC_TYPE_DIGITAL;

    const ui_fsm_state_t *actual = ui_fsm_get_state();
    assert_ui_state(expected, actual);
}

void test_ui_fsm_resets_to_disconnected_and_stops_rumble_on_disconnect(void)
{
    psc_state_t psc = make_connected_psc_state(PSC_TYPE_DUALSHOCK1);
    ui_fsm_handle_psc_state(&psc);

    navigate_to_screen(UI_SCREEN_RUMBLE);

    // activate both rumble motors
    ui_fsm_handle_input(UI_INPUT_SELECT);
    ui_fsm_handle_input(UI_INPUT_SELECT);
    ui_fsm_handle_input(UI_INPUT_SELECT);

    psc.is_connected = false;
    psc.type = PSC_TYPE_NONE;
    ui_fsm_handle_psc_state(&psc);

    const ui_fsm_state_t *actual = ui_fsm_get_state();
    assert_ui_state_disconnected(actual);
}

void test_ui_fsm_ignores_inputs_while_disconnected(void)
{
    ui_fsm_handle_tick(WELCOME_SCREEN_DURATION_MS);

    ui_fsm_handle_input(UI_INPUT_SELECT);
    ui_fsm_handle_input(UI_INPUT_DOWN);
    ui_fsm_handle_input(UI_INPUT_DOWN);
    ui_fsm_handle_input(UI_INPUT_UP);

    const ui_fsm_state_t *actual = ui_fsm_get_state();
    assert_ui_state_disconnected(actual);
}

void test_ui_fsm_cycles_valid_screens_for_ps1_digital(void)
{
    connect_controller(PSC_TYPE_DIGITAL);

    ui_screen_t expected_screens[] = {
        UI_SCREEN_INFO,
        UI_SCREEN_BUTTONS
    };

    assert_cycle_screens(expected_screens, ARRAY_LEN(expected_screens));
}

void test_ui_fsm_cycles_valid_screens_for_unknown_psc(void)
{
    connect_controller(PSC_TYPE_UNKNOWN);

    ui_screen_t expected_screens[] = {
        UI_SCREEN_INFO,
        UI_SCREEN_BUTTONS
    };

    assert_cycle_screens(expected_screens, ARRAY_LEN(expected_screens));
}

void test_ui_fsm_cycles_valid_screens_for_guitar_hero(void)
{
    connect_controller(PSC_TYPE_GUITAR_HERO);

    ui_screen_t expected_screens[] = {
        UI_SCREEN_INFO,
        UI_SCREEN_BUTTONS,
        UI_SCREEN_STICKS
    };

    assert_cycle_screens(expected_screens, ARRAY_LEN(expected_screens));
}

void test_ui_fsm_cycles_valid_screens_for_dualshock1(void)
{
    connect_controller(PSC_TYPE_DUALSHOCK1);

    ui_screen_t expected_screens[] = {
        UI_SCREEN_INFO,
        UI_SCREEN_BUTTONS,
        UI_SCREEN_STICKS,
        UI_SCREEN_RUMBLE
    };

    assert_cycle_screens(expected_screens, ARRAY_LEN(expected_screens));
}

void test_ui_fsm_cycles_all_screens_for_dualshock2(void)
{
    connect_controller(PSC_TYPE_DUALSHOCK2);

    ui_screen_t expected_screens[] = {
        UI_SCREEN_INFO,
        UI_SCREEN_BUTTONS,
        UI_SCREEN_STICKS,
        UI_SCREEN_PRESSURE,
        UI_SCREEN_RUMBLE
    };

    assert_cycle_screens(expected_screens, ARRAY_LEN(expected_screens));
}

void test_ui_fsm_wraps_back_to_buttons_screen_for_ps1_digital(void)
{
    connect_controller(PSC_TYPE_DIGITAL);

    assert_cycle_screen_back(UI_SCREEN_BUTTONS);
}

void test_ui_fsm_wraps_back_to_buttons_screen_for_unknown_psc(void)
{
    connect_controller(PSC_TYPE_UNKNOWN);

    assert_cycle_screen_back(UI_SCREEN_BUTTONS);
}

void test_ui_fsm_wraps_back_to_sticks_screen_for_guitar_hero(void)
{
    connect_controller(PSC_TYPE_GUITAR_HERO);

    assert_cycle_screen_back(UI_SCREEN_STICKS);
}

void test_ui_fsm_wraps_back_to_rumble_screen_for_dualshock1(void)
{
    connect_controller(PSC_TYPE_DUALSHOCK1);

    assert_cycle_screen_back(UI_SCREEN_RUMBLE);
}

void test_ui_fsm_wraps_back_to_rumble_screen_for_dualshock2(void)
{
    connect_controller(PSC_TYPE_DUALSHOCK2);

    assert_cycle_screen_back(UI_SCREEN_RUMBLE);
}

void test_ui_fsm_select_cycles_pressure_sub_pages_on_dualshock2(void)
{
    connect_controller(PSC_TYPE_DUALSHOCK2);
    navigate_to_screen(UI_SCREEN_PRESSURE);

    for (uint8_t i = 0u; i < UI_PRESSURE_PAGE_COUNT; i++)
    {
        const ui_fsm_state_t *state = ui_fsm_get_state();
        TEST_ASSERT_NOT_NULL(state);
        TEST_ASSERT_EQUAL_UINT8(i, state->sub_page);
        ui_fsm_handle_input(UI_INPUT_SELECT);
    }

    const ui_fsm_state_t *state = ui_fsm_get_state();
    TEST_ASSERT_NOT_NULL(state);
    TEST_ASSERT_EQUAL_UINT8(0u, state->sub_page);
}

void test_ui_fsm_sub_page_resets_to_zero_when_leaving_pressure_screen(void)
{
    connect_controller(PSC_TYPE_DUALSHOCK2);
    navigate_to_screen(UI_SCREEN_PRESSURE);

    // navigate to next sub_page
    ui_fsm_handle_input(UI_INPUT_SELECT);

    // navigate away from pressure screen
    ui_fsm_handle_input(UI_INPUT_UP);

    const ui_fsm_state_t *state = ui_fsm_get_state();
    TEST_ASSERT_NOT_NULL(state);
    TEST_ASSERT_EQUAL_UINT8(0u, state->sub_page);
}

void test_ui_fsm_select_cycles_rumble_modes(void)
{
    connect_controller(PSC_TYPE_DUALSHOCK1);
    navigate_to_screen(UI_SCREEN_RUMBLE);

    for (ui_rumble_mode_t mode = UI_RUMBLE_MODE_OFF; mode < UI_RUMBLE_MODE_COUNT; mode++)
    {
        const ui_fsm_state_t *state = ui_fsm_get_state();

        TEST_ASSERT_NOT_NULL(state);
        TEST_ASSERT_EQUAL_UINT8(mode, state->rumble_mode);

        if (mode & UI_RUMBLE_MODE_SMALL)
        {
            TEST_ASSERT_GREATER_THAN(0u, state->rumble_small);
        }
        else
        {
            TEST_ASSERT_EQUAL_UINT8(0u, state->rumble_small);
        }

        if (mode & UI_RUMBLE_MODE_LARGE)
        {
            TEST_ASSERT_GREATER_THAN(0u, state->rumble_large);
        }
        else
        {
            TEST_ASSERT_EQUAL_UINT8(0u, state->rumble_large);
        }

        ui_fsm_handle_input(UI_INPUT_SELECT);
    }

    TEST_ASSERT_EQUAL_UINT8(UI_RUMBLE_MODE_OFF, ui_fsm_get_state()->rumble_mode);
}

void test_ui_fsm_rumble_stops_when_leaving_rumble_screen(void)
{
    connect_controller(PSC_TYPE_DUALSHOCK1);
    navigate_to_screen(UI_SCREEN_RUMBLE);

    // cycle to rumble mode both
    ui_fsm_handle_input(UI_INPUT_SELECT);
    ui_fsm_handle_input(UI_INPUT_SELECT);
    ui_fsm_handle_input(UI_INPUT_SELECT);

    // navigate away from rumble screen
    ui_fsm_handle_input(UI_INPUT_UP);

    const ui_fsm_state_t *state = ui_fsm_get_state();
    TEST_ASSERT_NOT_NULL(state);
    TEST_ASSERT_EQUAL_UINT8(UI_RUMBLE_MODE_OFF, state->rumble_mode);
    TEST_ASSERT_EQUAL_UINT8(0u, state->rumble_small);
    TEST_ASSERT_EQUAL_UINT8(0u, state->rumble_large);
}

void test_ui_fsm_preserves_active_screen_during_ongoing_polling(void)
{
    psc_state_t psc = make_connected_psc_state(PSC_TYPE_DUALSHOCK2);
    ui_fsm_handle_psc_state(&psc);

    navigate_to_screen(UI_SCREEN_BUTTONS);

    psc.buttons = PSC_BUTTON_MASK_CROSS;
    ui_fsm_handle_psc_state(&psc);

    const ui_fsm_state_t *state = ui_fsm_get_state();
    TEST_ASSERT_NOT_NULL(state);
    TEST_ASSERT_EQUAL_UINT8(UI_SCREEN_BUTTONS, state->active_screen);
}

void test_ui_fsm_stays_on_welcome_before_duration_elapses(void)
{
    ui_fsm_handle_tick(WELCOME_SCREEN_DURATION_MS - 1u);

    const ui_fsm_state_t *state = ui_fsm_get_state();
    TEST_ASSERT_NOT_NULL(state);
    TEST_ASSERT_EQUAL_UINT8(UI_SCREEN_WELCOME, state->active_screen);
}

void test_ui_fsm_transitions_from_welcome_to_disconnected_after_timeout(void)
{
    ui_fsm_handle_tick(WELCOME_SCREEN_DURATION_MS / 2u);
    ui_fsm_handle_tick(WELCOME_SCREEN_DURATION_MS - WELCOME_SCREEN_DURATION_MS / 2u);

    const ui_fsm_state_t *state = ui_fsm_get_state();
    TEST_ASSERT_NOT_NULL(state);
    TEST_ASSERT_EQUAL_UINT8(UI_SCREEN_DISCONNECTED, state->active_screen);
}

void test_ui_fsm_input_during_welcome_screen_skips_it(void)
{
    ui_fsm_handle_input(UI_INPUT_SELECT);

    const ui_fsm_state_t *state = ui_fsm_get_state();
    TEST_ASSERT_NOT_NULL(state);
    TEST_ASSERT_EQUAL_UINT8(UI_SCREEN_DISCONNECTED, state->active_screen);
}


int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_ui_fsm_init_starts_in_welcome_state_with_rumble_off);
    RUN_TEST(test_ui_fsm_transitions_to_info_screen_when_controller_connects);
    RUN_TEST(test_ui_fsm_resets_to_disconnected_and_stops_rumble_on_disconnect);
    RUN_TEST(test_ui_fsm_ignores_inputs_while_disconnected);
    RUN_TEST(test_ui_fsm_cycles_valid_screens_for_ps1_digital);
    RUN_TEST(test_ui_fsm_cycles_valid_screens_for_unknown_psc);
    RUN_TEST(test_ui_fsm_cycles_valid_screens_for_guitar_hero);
    RUN_TEST(test_ui_fsm_cycles_valid_screens_for_dualshock1);
    RUN_TEST(test_ui_fsm_cycles_all_screens_for_dualshock2);
    RUN_TEST(test_ui_fsm_wraps_back_to_buttons_screen_for_ps1_digital);
    RUN_TEST(test_ui_fsm_wraps_back_to_buttons_screen_for_unknown_psc);
    RUN_TEST(test_ui_fsm_wraps_back_to_sticks_screen_for_guitar_hero);
    RUN_TEST(test_ui_fsm_wraps_back_to_rumble_screen_for_dualshock1);
    RUN_TEST(test_ui_fsm_wraps_back_to_rumble_screen_for_dualshock2);
    RUN_TEST(test_ui_fsm_select_cycles_pressure_sub_pages_on_dualshock2);
    RUN_TEST(test_ui_fsm_sub_page_resets_to_zero_when_leaving_pressure_screen);
    RUN_TEST(test_ui_fsm_select_cycles_rumble_modes);
    RUN_TEST(test_ui_fsm_rumble_stops_when_leaving_rumble_screen);
    RUN_TEST(test_ui_fsm_preserves_active_screen_during_ongoing_polling);
    RUN_TEST(test_ui_fsm_stays_on_welcome_before_duration_elapses);
    RUN_TEST(test_ui_fsm_transitions_from_welcome_to_disconnected_after_timeout);
    RUN_TEST(test_ui_fsm_input_during_welcome_screen_skips_it);

    return UNITY_END();
}
