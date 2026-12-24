#ifndef SR_74HC595_DRIVER_H
#define SR_74HC595_DRIVER_H

#include "port.h"


void sr_init(void);
void sr_write(uint8_t data);

#endif // SR_74HC595_DRIVER_H
