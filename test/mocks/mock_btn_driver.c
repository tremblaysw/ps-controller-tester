#include "mock_btn_driver.h"


static btn_event_t pending_event;
static bool was_init_called;
static uint16_t update_count;

void btn_driver_init(void)
{
    pending_event = BTN_EVENT_NONE;
    was_init_called = true;
}

void btn_driver_update(void)
{
    update_count++;
}

btn_event_t btn_driver_get_event(void)
{
    btn_event_t event = pending_event;
    pending_event = BTN_EVENT_NONE;
    return event;
}

void mock_btn_reset(void)
{
    pending_event = BTN_EVENT_NONE;
    was_init_called = false;
    update_count = 0u;
}
void mock_btn_push_event(btn_event_t event)
{
    pending_event = event;
}

bool mock_btn_was_init_called(void)
{
    return was_init_called;
}

uint16_t mock_btn_get_update_count(void)
{
    return update_count;
}
