#include "unity.h"

// btn_driver test declarations
extern void test_btn_driver_returns_none_when_idle(void);
extern void test_btn_driver_returns_up_pressed_event_when_up_pressed(void);
extern void test_btn_driver_returns_sel_pressed_event_when_sel_pressed(void);
extern void test_btn_driver_returns_dn_pressed_event_when_dn_pressed(void);
extern void test_btn_driver_returns_none_when_released(void);
extern void test_btn_driver_returns_press_event_when_repressed(void);
extern void test_btn_driver_returns_both_press_events_when_two_buttons_pressed_simultaneously(void);
extern void test_btn_driver_ignores_bounce_shorter_than_threshold(void);
extern void test_btn_driver_registers_single_press_after_debounce(void);

int main(void)
{
    UNITY_BEGIN();

    // btn_driver tests
    RUN_TEST(test_btn_driver_returns_none_when_idle);
    RUN_TEST(test_btn_driver_returns_up_pressed_event_when_up_pressed);
    RUN_TEST(test_btn_driver_returns_sel_pressed_event_when_sel_pressed);
    RUN_TEST(test_btn_driver_returns_dn_pressed_event_when_dn_pressed);
    RUN_TEST(test_btn_driver_returns_none_when_released);
    RUN_TEST(test_btn_driver_returns_press_event_when_repressed);
    RUN_TEST(test_btn_driver_returns_both_press_events_when_two_buttons_pressed_simultaneously);
    RUN_TEST(test_btn_driver_ignores_bounce_shorter_than_threshold);
    RUN_TEST(test_btn_driver_registers_single_press_after_debounce);

    return UNITY_END();
}
