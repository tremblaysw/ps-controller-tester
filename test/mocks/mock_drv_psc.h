#ifndef MOCK_DRV_PSC_H
#define MOCK_DRV_PSC_H

#include "drv_psc.h"


void mock_psc_reset(void);
void mock_psc_set_state(const psc_state_t *state);
bool mock_psc_was_init_called(void);
uint16_t mock_psc_get_update_count(void);
uint8_t mock_psc_get_rumble_small(void);
uint8_t mock_psc_get_rumble_large(void);

#endif // MOCK_DRV_PSC_H
