#ifndef MOCK_BTN_DRIVER_H
#define MOCK_BTN_DRIVER_H

#include "btn_driver.h"
#include "port.h"


void mock_btn_reset(void);
void mock_btn_push_event(btn_event_t event);
bool mock_btn_was_init_called(void);
uint16_t mock_btn_get_update_count(void);

#endif // MOCK_BTN_DRIVER_H
