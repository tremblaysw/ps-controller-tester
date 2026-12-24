#ifndef BTN_DRIVER_H
#define BTN_DRIVER_H

#include "port.h"


typedef enum
{
    BTN_EVENT_NONE,
    BTN_EVENT_UP_PRESSED,
    BTN_EVENT_SEL_PRESSED,
    BTN_EVENT_DN_PRESSED
} btn_event_t;

void btn_driver_init(void);
void btn_driver_update(void);
btn_event_t btn_driver_get_event(void);

#endif // BTN_DRIVER_H
