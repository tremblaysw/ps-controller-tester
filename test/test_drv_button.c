#include "app_config.h"
#include "drv_button.h"
#include "mock_hal_gpio.h"
#include "unity.h"


void setUp(void)
{
    mock_hal_gpio_reset();
    button_init();
}

void tearDown(void)
{
}

static void advance_updates(uint8_t count)
{
    for (uint8_t i = 0u; i < count; i++)
    {
        button_update();
    }
}

void test_button_init_clears_pending_events_and_state(void)
{
    mock_hal_gpio_set_pin(HAL_PIN_BUTTON_UP, HAL_GPIO_LOW);
    advance_updates(BUTTON_DEBOUNCE_SAMPLES);

    button_init();

    TEST_ASSERT_EQUAL_INT(BUTTON_EVENT_NONE, button_get_event());
    advance_updates(BUTTON_DEBOUNCE_SAMPLES);

    TEST_ASSERT_EQUAL_INT(BUTTON_EVENT_UP_PRESSED, button_get_event());
}

void test_button_get_event_returns_none_when_idle(void)
{
    advance_updates(BUTTON_DEBOUNCE_SAMPLES);

    TEST_ASSERT_EQUAL_INT(BUTTON_EVENT_NONE, button_get_event());
}

void test_button_get_event_returns_up_pressed_event_when_up_pressed(void)
{
    mock_hal_gpio_set_pin(HAL_PIN_BUTTON_UP, HAL_GPIO_LOW);
    advance_updates(BUTTON_DEBOUNCE_SAMPLES);

    TEST_ASSERT_EQUAL_INT(BUTTON_EVENT_UP_PRESSED, button_get_event());
}

void test_button_get_event_returns_select_pressed_event_when_select_pressed(void)
{
    mock_hal_gpio_set_pin(HAL_PIN_BUTTON_SELECT, HAL_GPIO_LOW);
    advance_updates(BUTTON_DEBOUNCE_SAMPLES);

    TEST_ASSERT_EQUAL_INT(BUTTON_EVENT_SELECT_PRESSED, button_get_event());
}

void test_button_get_event_returns_down_pressed_event_when_down_pressed(void)
{
    mock_hal_gpio_set_pin(HAL_PIN_BUTTON_DOWN, HAL_GPIO_LOW);
    advance_updates(BUTTON_DEBOUNCE_SAMPLES);

    TEST_ASSERT_EQUAL_INT(BUTTON_EVENT_DOWN_PRESSED, button_get_event());
}

void test_button_get_event_returns_none_when_released(void)
{
    // button pressed
    mock_hal_gpio_set_pin(HAL_PIN_BUTTON_SELECT, HAL_GPIO_LOW);
    advance_updates(BUTTON_DEBOUNCE_SAMPLES);

    // press actually registers and is consumed
    TEST_ASSERT_EQUAL_INT(BUTTON_EVENT_SELECT_PRESSED, button_get_event());

    // button released
    mock_hal_gpio_set_pin(HAL_PIN_BUTTON_SELECT, HAL_GPIO_HIGH);
    advance_updates(BUTTON_DEBOUNCE_SAMPLES);

    // release doesn't register an event
    TEST_ASSERT_EQUAL_INT(BUTTON_EVENT_NONE, button_get_event());
}

void test_button_get_event_returns_press_event_when_repressed(void)
{
    // button press
    mock_hal_gpio_set_pin(HAL_PIN_BUTTON_SELECT, HAL_GPIO_LOW);
    advance_updates(BUTTON_DEBOUNCE_SAMPLES);

    // press registers and clears
    TEST_ASSERT_EQUAL_INT(BUTTON_EVENT_SELECT_PRESSED, button_get_event());

    mock_hal_gpio_set_pin(HAL_PIN_BUTTON_SELECT, HAL_GPIO_HIGH);
    advance_updates(BUTTON_DEBOUNCE_SAMPLES);

    TEST_ASSERT_EQUAL_INT(BUTTON_EVENT_NONE, button_get_event());

    // button re-press
    mock_hal_gpio_set_pin(HAL_PIN_BUTTON_SELECT, HAL_GPIO_LOW);
    advance_updates(BUTTON_DEBOUNCE_SAMPLES);

    // button re-press registers
    TEST_ASSERT_EQUAL_INT(BUTTON_EVENT_SELECT_PRESSED, button_get_event());
}

void test_button_get_event_returns_both_press_events_when_two_buttons_pressed_simultaneously(void)
{
    mock_hal_gpio_set_pin(HAL_PIN_BUTTON_SELECT, HAL_GPIO_LOW);
    mock_hal_gpio_set_pin(HAL_PIN_BUTTON_UP, HAL_GPIO_LOW);
    advance_updates(BUTTON_DEBOUNCE_SAMPLES);

    TEST_ASSERT_NOT_EQUAL_INT(BUTTON_EVENT_NONE, button_get_event());
    TEST_ASSERT_NOT_EQUAL_INT(BUTTON_EVENT_NONE, button_get_event());
}

void test_button_update_ignores_bounce_shorter_than_threshold(void)
{
    mock_hal_gpio_set_pin(HAL_PIN_BUTTON_UP, HAL_GPIO_LOW);

    advance_updates(BUTTON_DEBOUNCE_SAMPLES - 1u);

    mock_hal_gpio_set_pin(HAL_PIN_BUTTON_UP, HAL_GPIO_HIGH);
    button_update();

    TEST_ASSERT_EQUAL_INT(BUTTON_EVENT_NONE, button_get_event());
}

void test_button_update_registers_single_press_after_debounce(void)
{
    mock_hal_gpio_set_pin(HAL_PIN_BUTTON_SELECT, HAL_GPIO_LOW);

    advance_updates(BUTTON_DEBOUNCE_SAMPLES);

    TEST_ASSERT_EQUAL_INT(BUTTON_EVENT_SELECT_PRESSED, button_get_event());

    button_update();

    TEST_ASSERT_EQUAL_INT(BUTTON_EVENT_NONE, button_get_event());
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_button_init_clears_pending_events_and_state);
    RUN_TEST(test_button_get_event_returns_none_when_idle);
    RUN_TEST(test_button_get_event_returns_up_pressed_event_when_up_pressed);
    RUN_TEST(test_button_get_event_returns_select_pressed_event_when_select_pressed);
    RUN_TEST(test_button_get_event_returns_down_pressed_event_when_down_pressed);
    RUN_TEST(test_button_get_event_returns_none_when_released);
    RUN_TEST(test_button_get_event_returns_press_event_when_repressed);
    RUN_TEST(test_button_get_event_returns_both_press_events_when_two_buttons_pressed_simultaneously);
    RUN_TEST(test_button_update_ignores_bounce_shorter_than_threshold);
    RUN_TEST(test_button_update_registers_single_press_after_debounce);

    return UNITY_END();
}
