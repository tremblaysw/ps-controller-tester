#ifndef UI_VIEW_H
#define UI_VIEW_H

#include "psc_driver.h"
#include "ui_fsm.h"


void ui_view_init(void);
void ui_view_render(const ui_fsm_state_t *ui_state, const psc_state_t *psc_state);

#endif // UI_VIEW_H
