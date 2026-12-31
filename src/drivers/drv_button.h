#ifndef DRV_BUTTON_H
#define DRV_BUTTON_H

#include "port.h"


typedef enum
{
    BUTTON_EVENT_NONE,
    BUTTON_EVENT_UP_PRESSED,
    BUTTON_EVENT_SELECT_PRESSED,
    BUTTON_EVENT_DOWN_PRESSED
} button_event_t;

void button_init(void);
void button_update(void);
button_event_t button_get_event(void);

#endif // DRV_BUTTON_H
