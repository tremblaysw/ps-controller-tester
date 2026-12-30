#include "app.h"
#include "app_config.h"
#include "mock_btn_driver.h"
#include "mock_hal_timer.h"
#include "mock_lcd_hd44780_driver.h"
#include "mock_psc_driver.h"
#include "ui_fsm.h"
#include "ui_view_assets.h"
#include "unity.h"


void setUp(void)
{
    mock_hal_timer_reset();
    mock_btn_reset();
    mock_psc_reset();
    mock_lcd_reset();

    app_init();
}

void tearDown(void)
{
}

void test_app_init_initializes_drivers_and_renders_welcome_screen(void)
{
    app_init();

    TEST_ASSERT_TRUE(mock_hal_timer_was_init_called());
    TEST_ASSERT_TRUE(mock_btn_was_init_called());
    TEST_ASSERT_TRUE(mock_psc_was_init_called());
    TEST_ASSERT_TRUE(mock_lcd_was_init_called());
    TEST_ASSERT_EQUAL_STRING(UI_STRING_WELCOME_0, mock_lcd_get_line(0u));
    TEST_ASSERT_EQUAL_STRING(UI_STRING_WELCOME_1, mock_lcd_get_line(1u));
}

void test_app_update_transitions_from_welcome_to_disconnected_after_timeout(void)
{
    mock_hal_timer_advance_ms(WELCOME_SCREEN_DURATION_MS);
    app_update();

    TEST_ASSERT_EQUAL_STRING(UI_STRING_DISCONNECTED_0, mock_lcd_get_line(0u));
    TEST_ASSERT_EQUAL_STRING(UI_STRING_DISCONNECTED_1, mock_lcd_get_line(1u));
}

void test_app_update_polls_buttons_at_btn_poll_interval(void)
{
    mock_hal_timer_advance_ms(BTN_POLL_INTERVAL_MS - 1u);
    app_update();
    TEST_ASSERT_EQUAL_UINT16(0u, mock_btn_get_update_count());

    mock_hal_timer_advance_ms(1u);
    app_update();
    TEST_ASSERT_EQUAL_UINT16(1u, mock_btn_get_update_count());

    for (uint16_t i = 2u; i < 5u; i++)
    {
        mock_hal_timer_advance_ms(BTN_POLL_INTERVAL_MS);
        app_update();

        TEST_ASSERT_EQUAL_UINT16(i, mock_btn_get_update_count());
    }
}

void test_app_update_polls_controller_at_psc_poll_interval_and_shows_info_screen(void)
{
    psc_state_t psc_state = {
        .is_connected = true,
        .type = PSC_TYPE_DUALSHOCK2
    };

    mock_psc_set_state(&psc_state);

    mock_hal_timer_advance_ms(PSC_POLL_INTERVAL_MS - 1u);
    app_update();
    TEST_ASSERT_EQUAL_UINT16(0u, mock_psc_get_update_count());

    mock_hal_timer_advance_ms(1u);
    app_update();
    TEST_ASSERT_EQUAL_UINT16(1u, mock_psc_get_update_count());

    mock_hal_timer_advance_ms(LCD_REFRESH_INTERVAL_MS);
    app_update();

    TEST_ASSERT_EQUAL_STRING(UI_STRING_INFO_DUALSHOCK2, mock_lcd_get_line(0u));
    TEST_ASSERT_EQUAL_STRING(UI_STRING_INFO_ROW_1, mock_lcd_get_line(1u));
}

void test_app_update_syncs_rumble_motors_to_psc_driver_on_rumble_screen(void)
{
    psc_state_t psc_state = {
        .is_connected = true,
        .type = PSC_TYPE_DUALSHOCK2
    };

    // connect controller
    mock_psc_set_state(&psc_state);
    mock_hal_timer_advance_ms(PSC_POLL_INTERVAL_MS);
    app_update();

    // navigate to rumble screen
    mock_btn_push_event(BTN_EVENT_UP_PRESSED);
    mock_hal_timer_advance_ms(BTN_POLL_INTERVAL_MS);
    app_update();

    // cycle through rumble modes
    for (ui_rumble_mode_t mode = 0u; mode < UI_RUMBLE_MODE_BOTH; mode++)
    {
        mock_btn_push_event(BTN_EVENT_SEL_PRESSED);
        mock_hal_timer_advance_ms(BTN_POLL_INTERVAL_MS);
        app_update();
    }

    mock_hal_timer_advance_ms(PSC_POLL_INTERVAL_MS);
    app_update();

    TEST_ASSERT_GREATER_THAN_UINT8(0u, mock_psc_get_rumble_small());
    TEST_ASSERT_GREATER_THAN_UINT8(0u, mock_psc_get_rumble_large());
}

void test_app_update_refreshes_lcd_at_lcd_refresh_interval(void)
{
    psc_state_t psc_state = {
        .is_connected = true,
        .type = PSC_TYPE_DIGITAL
    };

    // connect controller
    mock_psc_set_state(&psc_state);
    mock_hal_timer_advance_ms(PSC_POLL_INTERVAL_MS);
    app_update();

    // advance to 49ms (1ms shy of LCD_REFRESH_INTERVAL_MS) -> lcd still shows welcome screen
    mock_hal_timer_advance_ms(LCD_REFRESH_INTERVAL_MS - PSC_POLL_INTERVAL_MS - 1u);
    app_update();
    TEST_ASSERT_EQUAL_STRING(UI_STRING_WELCOME_0, mock_lcd_get_line(0u));
    TEST_ASSERT_EQUAL_STRING(UI_STRING_WELCOME_1, mock_lcd_get_line(1u));

    mock_hal_timer_advance_ms(1u);
    app_update();
    TEST_ASSERT_EQUAL_STRING(UI_STRING_INFO_DIGITAL, mock_lcd_get_line(0u));
    TEST_ASSERT_EQUAL_STRING(UI_STRING_INFO_ROW_1, mock_lcd_get_line(1u));
}


int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_app_init_initializes_drivers_and_renders_welcome_screen);
    RUN_TEST(test_app_update_transitions_from_welcome_to_disconnected_after_timeout);
    RUN_TEST(test_app_update_polls_buttons_at_btn_poll_interval);
    RUN_TEST(test_app_update_polls_controller_at_psc_poll_interval_and_shows_info_screen);
    RUN_TEST(test_app_update_syncs_rumble_motors_to_psc_driver_on_rumble_screen);
    RUN_TEST(test_app_update_refreshes_lcd_at_lcd_refresh_interval);

    return UNITY_END();
}
