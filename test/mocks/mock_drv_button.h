#ifndef MOCK_DRV_BUTTON_H
#define MOCK_DRV_BUTTON_H

#include "drv_button.h"
#include "port.h"


void mock_button_reset(void);
void mock_button_push_event(button_event_t event);
bool mock_button_was_init_called(void);
uint16_t mock_button_get_update_count(void);

#endif // MOCK_DRV_BUTTON_H
