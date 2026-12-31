#include "app_config.h"
#include "mock_lcd_hd44780_driver.h"
#include "ui_view_assets.h"
#include "ui_view.h"
#include "unity.h"
#include <stdio.h>


#define ARRAY_LEN(arr) ((uint8_t)(sizeof(arr) / sizeof((arr)[0u])))

void setUp(void)
{
    mock_lcd_reset();
    ui_view_init();
}

void tearDown(void)
{
}

static void assert_lcd_screen(const char *expected_row_0, const char *expected_row_1)
{
    TEST_ASSERT_EQUAL_STRING(expected_row_0, mock_lcd_get_line(0u));
    TEST_ASSERT_EQUAL_STRING(expected_row_1, mock_lcd_get_line(1u));
}

void test_ui_view_init_registers_triangle_and_square_custom_chars(void)
{
    ui_view_init();

    uint8_t charmap[LCD_CUSTOM_CHAR_ROWS];

    TEST_ASSERT_TRUE(mock_lcd_get_custom_char(1u, charmap));
    TEST_ASSERT_EQUAL_UINT8_ARRAY(ui_char_triangle, charmap, LCD_CUSTOM_CHAR_ROWS);

    TEST_ASSERT_TRUE(mock_lcd_get_custom_char(2u, charmap));
    TEST_ASSERT_EQUAL_UINT8_ARRAY(ui_char_square, charmap, LCD_CUSTOM_CHAR_ROWS);
}

void test_ui_view_renders_welcome_screen(void)
{
    ui_fsm_state_t ui_state = {
        .active_screen = UI_SCREEN_WELCOME
    };
    psc_state_t psc_state = { 0u };

    ui_view_render(&ui_state, &psc_state);

    assert_lcd_screen(UI_STRING_WELCOME_0, UI_STRING_WELCOME_1);
}

void test_ui_view_renders_disconnected_screen(void)
{
    ui_fsm_state_t ui_state = {
        .active_screen = UI_SCREEN_DISCONNECTED
    };
    psc_state_t psc_state = { 0u };

    ui_view_render(&ui_state, &psc_state);

    assert_lcd_screen(UI_STRING_DISCONNECTED_0, UI_STRING_DISCONNECTED_1);
}

void test_ui_view_renders_disconnected_screen_on_null_inputs(void)
{
    ui_view_render(NULL, NULL);

    assert_lcd_screen(UI_STRING_DISCONNECTED_0, UI_STRING_DISCONNECTED_1);
}

void test_ui_view_renders_info_screen_for_each_controller_type(void)
{
    const char info_rows_0[PSC_TYPE_COUNT][LCD_COLS + 1u] = {
        [PSC_TYPE_NONE] = UI_STRING_INFO_UNKNOWN,
        [PSC_TYPE_DIGITAL] = UI_STRING_INFO_DIGITAL,
        [PSC_TYPE_DUALSHOCK1] = UI_STRING_INFO_DUALSHOCK1,
        [PSC_TYPE_DUALSHOCK2] = UI_STRING_INFO_DUALSHOCK2,
        [PSC_TYPE_GUITAR_HERO] = UI_STRING_INFO_GUITAR_HERO,
        [PSC_TYPE_UNKNOWN] = UI_STRING_INFO_UNKNOWN
    };

    ui_fsm_state_t ui_state = {
        .active_screen = UI_SCREEN_INFO
    };
    psc_state_t psc_state = {
        .is_connected = true,
    };

    for (psc_state.type = PSC_TYPE_DIGITAL; psc_state.type < PSC_TYPE_COUNT; psc_state.type++)
    {
        ui_view_render(&ui_state, &psc_state);

        assert_lcd_screen(info_rows_0[psc_state.type], UI_STRING_INFO_ROW_1);
    }
}

void test_ui_view_renders_buttons_screen_with_hex_mask_and_button_name(void)
{
    typedef struct
    {
        uint16_t mask;
        const char *expected_row_1;
    } button_test_case_t;

    static const button_test_case_t test_cases[] = {
        { 0x0000u, UI_STRING_BUTTONS_NONE },
        { PSC_BUTTON_MASK_TRIANGLE, "\x01 TRIANGLE      " },
        { PSC_BUTTON_MASK_CIRCLE, "O CIRCLE        " },
        { PSC_BUTTON_MASK_CROSS, "X CROSS         " },
        { PSC_BUTTON_MASK_SQUARE, "\x02 SQUARE        " },
        { PSC_BUTTON_MASK_START, "START           " },
        { PSC_BUTTON_MASK_SELECT, "SELECT          " },
        { PSC_BUTTON_MASK_L1, "L1              " },
        { PSC_BUTTON_MASK_R1, "R1              " },
        { PSC_BUTTON_MASK_UP, "UP              " },
        { PSC_BUTTON_MASK_UP | PSC_BUTTON_MASK_CIRCLE, "UP              " },
    };

    ui_fsm_state_t ui_state = {
        .active_screen = UI_SCREEN_BUTTONS
    };

    psc_state_t psc_state = {
        .is_connected = true,
        .type = PSC_TYPE_DUALSHOCK2
    };

    char expected_row_0[LCD_COLS + 1u];

    for (uint8_t i = 0u; i < ARRAY_LEN(test_cases); i++)
    {
        psc_state.buttons = test_cases[i].mask;
        snprintf(expected_row_0, sizeof(expected_row_0), UI_STRING_BUTTONS_PATTERN, test_cases[i].mask);

        ui_view_render(&ui_state, &psc_state);

        assert_lcd_screen(expected_row_0, test_cases[i].expected_row_1);
    }
}

void test_ui_view_renders_sticks_screen_for_dualshock(void)
{
    ui_fsm_state_t ui_state = {
        .active_screen = UI_SCREEN_STICKS
    };

    psc_state_t psc_state = {
        .is_connected = true,
        .type = PSC_TYPE_DUALSHOCK2,
        .lx = 0x12u,
        .ly = 0x34u,
        .rx = 0x56u,
        .ry = 0x78u
    };

    char expected_row_0[LCD_COLS + 1u];
    char expected_row_1[LCD_COLS + 1u];

    snprintf(expected_row_0, sizeof(expected_row_0), UI_STRING_STICKS_ROW_0_PATTERN, psc_state.lx, psc_state.ly);
    snprintf(expected_row_1, sizeof(expected_row_1), UI_STRING_STICKS_ROW_1_PATTERN, psc_state.rx, psc_state.ry);

    ui_view_render(&ui_state, &psc_state);

    assert_lcd_screen(expected_row_0, expected_row_1);
}

void test_ui_view_renders_sticks_screen_for_guitar_hero(void)
{
    ui_fsm_state_t ui_state = {
        .active_screen = UI_SCREEN_STICKS
    };

    psc_state_t psc_state = {
        .is_connected = true,
        .type = PSC_TYPE_GUITAR_HERO,
        .lx = 0x7Fu,
        .ly = 0x7Fu,
        .rx = 0x4Cu,
        .ry = 0x7Fu
    };

    char expected_row_1[LCD_COLS + 1u];
    snprintf(expected_row_1, sizeof(expected_row_1), UI_STRING_STICKS_GH_PATTERN, psc_state.rx);

    ui_view_render(&ui_state, &psc_state);

    assert_lcd_screen(UI_STRING_STICKS_GH_ROW_0, expected_row_1);
}

void test_ui_view_renders_all_three_pressure_pages_for_dualshock2(void)
{
    static char expected_rows[UI_PRESSURE_PAGE_COUNT][LCD_ROWS][LCD_COLS + 1u];

    snprintf(expected_rows[0u][0u], LCD_COLS + 1u, UI_STRING_PRESSURE_P0_R0_PATTERN, 0x11u, 0x22u);
    snprintf(expected_rows[0u][1u], LCD_COLS + 1u, UI_STRING_PRESSURE_P0_R1_PATTERN, 0x33u, 0x44u);
    snprintf(expected_rows[1u][0u], LCD_COLS + 1u, UI_STRING_PRESSURE_P1_R0_PATTERN, 0x55u, 0x66u);
    snprintf(expected_rows[1u][1u], LCD_COLS + 1u, UI_STRING_PRESSURE_P1_R1_PATTERN, 0x77u, 0x88u);
    snprintf(expected_rows[2u][0u], LCD_COLS + 1u, UI_STRING_PRESSURE_P2_R0_PATTERN, 0x99u, 0xAAu);
    snprintf(expected_rows[2u][1u], LCD_COLS + 1u, UI_STRING_PRESSURE_P2_R1_PATTERN, 0xBBu, 0xCCu);

    ui_fsm_state_t ui_state = {
        .active_screen = UI_SCREEN_PRESSURE
    };

    psc_state_t psc_state = {
        .is_connected = true,
        .type = PSC_TYPE_DUALSHOCK2,
        .pressure = {
            [PSC_PRESSURE_UP] = 0x11u,
            [PSC_PRESSURE_DOWN] = 0x22u,
            [PSC_PRESSURE_LEFT] = 0x33u,
            [PSC_PRESSURE_RIGHT] = 0x44u,
            [PSC_PRESSURE_TRIANGLE] = 0x55u,
            [PSC_PRESSURE_CIRCLE] = 0x66u,
            [PSC_PRESSURE_CROSS] = 0x77u,
            [PSC_PRESSURE_SQUARE] = 0x88u,
            [PSC_PRESSURE_L1] = 0x99u,
            [PSC_PRESSURE_R1] = 0xAAu,
            [PSC_PRESSURE_L2] = 0xBBu,
            [PSC_PRESSURE_R2] = 0xCCu }
    };

    for (uint8_t page = 0u; page < UI_PRESSURE_PAGE_COUNT; page++)
    {
        ui_state.sub_page = page;
        ui_view_render(&ui_state, &psc_state);

        assert_lcd_screen(expected_rows[page][0u], expected_rows[page][1u]);
    }
}


void test_ui_view_renders_rumble_screen_for_each_rumble_mode(void)
{
    const char rumble_rows_1[UI_RUMBLE_MODE_COUNT][LCD_COLS + 1u] = {
        [UI_RUMBLE_MODE_OFF] = UI_STRING_RUMBLE_OFF,
        [UI_RUMBLE_MODE_SMALL] = UI_STRING_RUMBLE_SMALL,
        [UI_RUMBLE_MODE_LARGE] = UI_STRING_RUMBLE_LARGE,
        [UI_RUMBLE_MODE_BOTH] = UI_STRING_RUMBLE_BOTH,
    };

    ui_fsm_state_t ui_state = {
        .active_screen = UI_SCREEN_RUMBLE
    };

    psc_state_t psc_state = {
        .is_connected = true,
        .type = PSC_TYPE_DUALSHOCK1,
    };

    for (ui_rumble_mode_t mode = UI_RUMBLE_MODE_OFF; mode < UI_RUMBLE_MODE_COUNT; mode++)
    {
        ui_state.rumble_mode = mode;

        ui_view_render(&ui_state, &psc_state);

        assert_lcd_screen(UI_STRING_RUMBLE_ROW_0, rumble_rows_1[mode]);
    }
}

void test_ui_view_skips_lcd_writes_when_rendered_content_is_unchanged(void)
{
    ui_fsm_state_t ui_state = {
        .active_screen = UI_SCREEN_INFO
    };

    psc_state_t psc_state = {
        .is_connected = true,
        .type = PSC_TYPE_DIGITAL,
    };

    ui_view_render(&ui_state, &psc_state);
    uint16_t first_write_count = mock_lcd_get_write_count();
    ui_view_render(&ui_state, &psc_state);

    TEST_ASSERT_GREATER_THAN_UINT16(0u, first_write_count);
    TEST_ASSERT_EQUAL_UINT16(first_write_count, mock_lcd_get_write_count());
}

void test_ui_view_updates_only_changed_row_when_single_line_changes(void)
{
    ui_fsm_state_t ui_state = {
        .active_screen = UI_SCREEN_RUMBLE,
        .rumble_mode = UI_RUMBLE_MODE_OFF
    };

    psc_state_t psc_state = {
        .is_connected = true,
        .type = PSC_TYPE_DUALSHOCK1,
    };

    ui_view_render(&ui_state, &psc_state);
    uint16_t first_write_count = mock_lcd_get_write_count();

    ui_state.rumble_mode = UI_RUMBLE_MODE_SMALL;
    ui_view_render(&ui_state, &psc_state);

    uint16_t delta_writes = mock_lcd_get_write_count() - first_write_count;
    // set lcd cursor (1) + lcd puts(1)
    TEST_ASSERT_EQUAL_UINT16(2u, delta_writes);
    assert_lcd_screen(UI_STRING_RUMBLE_ROW_0, UI_STRING_RUMBLE_SMALL);
}


int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_ui_view_init_registers_triangle_and_square_custom_chars);
    RUN_TEST(test_ui_view_renders_welcome_screen);
    RUN_TEST(test_ui_view_renders_disconnected_screen);
    RUN_TEST(test_ui_view_renders_disconnected_screen_on_null_inputs);
    RUN_TEST(test_ui_view_renders_info_screen_for_each_controller_type);
    RUN_TEST(test_ui_view_renders_buttons_screen_with_hex_mask_and_button_name);
    RUN_TEST(test_ui_view_renders_sticks_screen_for_dualshock);
    RUN_TEST(test_ui_view_renders_sticks_screen_for_guitar_hero);
    RUN_TEST(test_ui_view_renders_all_three_pressure_pages_for_dualshock2);
    RUN_TEST(test_ui_view_renders_rumble_screen_for_each_rumble_mode);
    RUN_TEST(test_ui_view_skips_lcd_writes_when_rendered_content_is_unchanged);
    RUN_TEST(test_ui_view_updates_only_changed_row_when_single_line_changes);

    return UNITY_END();
}
