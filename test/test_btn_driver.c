#include "app_config.h"
#include "btn_driver.h"
#include "mock_hal_gpio.h"
#include "unity.h"


void setUp(void)
{
    mock_hal_gpio_reset();
    btn_driver_init();
}

void tearDown(void)
{
}

static void advance_updates(uint8_t count)
{
    for (uint8_t i = 0u; i < count; i++)
    {
        btn_driver_update();
    }
}

void test_btn_driver_init_clears_pending_events_and_state(void)
{
    mock_hal_gpio_set_pin(HAL_PIN_BTN_UP, HAL_GPIO_LOW);
    advance_updates(BTN_DEBOUNCE_SAMPLES);

    btn_driver_init();

    TEST_ASSERT_EQUAL_INT(BTN_EVENT_NONE, btn_driver_get_event());
    advance_updates(BTN_DEBOUNCE_SAMPLES);

    TEST_ASSERT_EQUAL_INT(BTN_EVENT_UP_PRESSED, btn_driver_get_event());
}

void test_btn_driver_returns_none_when_idle(void)
{
    advance_updates(BTN_DEBOUNCE_SAMPLES);

    TEST_ASSERT_EQUAL_INT(BTN_EVENT_NONE, btn_driver_get_event());
}

void test_btn_driver_returns_up_pressed_event_when_up_pressed(void)
{
    mock_hal_gpio_set_pin(HAL_PIN_BTN_UP, HAL_GPIO_LOW);
    advance_updates(BTN_DEBOUNCE_SAMPLES);

    TEST_ASSERT_EQUAL_INT(BTN_EVENT_UP_PRESSED, btn_driver_get_event());
}

void test_btn_driver_returns_sel_pressed_event_when_sel_pressed(void)
{
    mock_hal_gpio_set_pin(HAL_PIN_BTN_SEL, HAL_GPIO_LOW);
    advance_updates(BTN_DEBOUNCE_SAMPLES);

    TEST_ASSERT_EQUAL_INT(BTN_EVENT_SEL_PRESSED, btn_driver_get_event());
}

void test_btn_driver_returns_dn_pressed_event_when_dn_pressed(void)
{
    mock_hal_gpio_set_pin(HAL_PIN_BTN_DN, HAL_GPIO_LOW);
    advance_updates(BTN_DEBOUNCE_SAMPLES);

    TEST_ASSERT_EQUAL_INT(BTN_EVENT_DN_PRESSED, btn_driver_get_event());
}

void test_btn_driver_returns_none_when_released(void)
{
    // btn pressed
    mock_hal_gpio_set_pin(HAL_PIN_BTN_SEL, HAL_GPIO_LOW);
    advance_updates(BTN_DEBOUNCE_SAMPLES);

    // press actually registers and is consumed
    TEST_ASSERT_EQUAL_INT(BTN_EVENT_SEL_PRESSED, btn_driver_get_event());

    // btn released
    mock_hal_gpio_set_pin(HAL_PIN_BTN_SEL, HAL_GPIO_HIGH);
    advance_updates(BTN_DEBOUNCE_SAMPLES);

    // release doesn't register an event
    TEST_ASSERT_EQUAL_INT(BTN_EVENT_NONE, btn_driver_get_event());
}

void test_btn_driver_returns_press_event_when_repressed(void)
{
    // btn press
    mock_hal_gpio_set_pin(HAL_PIN_BTN_SEL, HAL_GPIO_LOW);
    advance_updates(BTN_DEBOUNCE_SAMPLES);

    // press registers and clears
    TEST_ASSERT_EQUAL_INT(BTN_EVENT_SEL_PRESSED, btn_driver_get_event());

    mock_hal_gpio_set_pin(HAL_PIN_BTN_SEL, HAL_GPIO_HIGH);
    advance_updates(BTN_DEBOUNCE_SAMPLES);

    TEST_ASSERT_EQUAL_INT(BTN_EVENT_NONE, btn_driver_get_event());

    // btn re-press
    mock_hal_gpio_set_pin(HAL_PIN_BTN_SEL, HAL_GPIO_LOW);
    advance_updates(BTN_DEBOUNCE_SAMPLES);

    // btn re-press registers
    TEST_ASSERT_EQUAL_INT(BTN_EVENT_SEL_PRESSED, btn_driver_get_event());
}

void test_btn_driver_returns_both_press_events_when_two_buttons_pressed_simultaneously(void)
{
    mock_hal_gpio_set_pin(HAL_PIN_BTN_SEL, HAL_GPIO_LOW);
    mock_hal_gpio_set_pin(HAL_PIN_BTN_UP, HAL_GPIO_LOW);
    advance_updates(BTN_DEBOUNCE_SAMPLES);

    TEST_ASSERT_NOT_EQUAL_INT(BTN_EVENT_NONE, btn_driver_get_event());
    TEST_ASSERT_NOT_EQUAL_INT(BTN_EVENT_NONE, btn_driver_get_event());
}

void test_btn_driver_ignores_bounce_shorter_than_threshold(void)
{
    mock_hal_gpio_set_pin(HAL_PIN_BTN_UP, HAL_GPIO_LOW);

    advance_updates(BTN_DEBOUNCE_SAMPLES - 1u);

    mock_hal_gpio_set_pin(HAL_PIN_BTN_UP, HAL_GPIO_HIGH);
    btn_driver_update();

    TEST_ASSERT_EQUAL_INT(BTN_EVENT_NONE, btn_driver_get_event());
}

void test_btn_driver_registers_single_press_after_debounce(void)
{
    mock_hal_gpio_set_pin(HAL_PIN_BTN_SEL, HAL_GPIO_LOW);

    advance_updates(BTN_DEBOUNCE_SAMPLES);

    TEST_ASSERT_EQUAL_INT(BTN_EVENT_SEL_PRESSED, btn_driver_get_event());

    btn_driver_update();

    TEST_ASSERT_EQUAL_INT(BTN_EVENT_NONE, btn_driver_get_event());
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_btn_driver_init_clears_pending_events_and_state);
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
