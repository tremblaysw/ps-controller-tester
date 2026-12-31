#include "mock_drv_button.h"


static button_event_t pending_event;
static bool was_init_called;
static uint16_t update_count;

void button_init(void)
{
    pending_event = BUTTON_EVENT_NONE;
    was_init_called = true;
}

void button_update(void)
{
    update_count++;
}

button_event_t button_get_event(void)
{
    button_event_t event = pending_event;
    pending_event = BUTTON_EVENT_NONE;
    return event;
}

void mock_button_reset(void)
{
    pending_event = BUTTON_EVENT_NONE;
    was_init_called = false;
    update_count = 0u;
}
void mock_button_push_event(button_event_t event)
{
    pending_event = event;
}

bool mock_button_was_init_called(void)
{
    return was_init_called;
}

uint16_t mock_button_get_update_count(void)
{
    return update_count;
}
