#ifndef PSC_DRIVER_H
#define PSC_DRIVER_H

#include "port.h"


typedef enum
{
    PSC_TYPE_NONE = 0U,
    PSC_TYPE_DIGITAL,
    PSC_TYPE_DUALSHOCK1,
    PSC_TYPE_DUALSHOCK2,
    PSC_TYPE_GUITAR_HERO,
    PSC_TYPE_UNKNOWN

} psc_type_t;

typedef enum
{
    PSC_BTN_MSK_SELECT   = 1U << 0,
    PSC_BTN_MSK_L3       = 1U << 1,
    PSC_BTN_MSK_R3       = 1U << 2,
    PSC_BTN_MSK_START    = 1U << 3,
    PSC_BTN_MSK_UP       = 1U << 4,
    PSC_BTN_MSK_RIGHT    = 1U << 5,
    PSC_BTN_MSK_DOWN     = 1U << 6,
    PSC_BTN_MSK_LEFT     = 1U << 7,
    PSC_BTN_MSK_L2       = 1U << 8,
    PSC_BTN_MSK_R2       = 1U << 9,
    PSC_BTN_MSK_L1       = 1U << 10,
    PSC_BTN_MSK_R1       = 1U << 11,
    PSC_BTN_MSK_TRIANGLE = 1U << 12,
    PSC_BTN_MSK_CIRCLE   = 1U << 13,
    PSC_BTN_MSK_CROSS    = 1U << 14,
    PSC_BTN_MSK_SQUARE   = 1U << 15
} psc_button_mask_t;

typedef enum
{
    PSC_PRESSURE_RIGHT = 0U,
    PSC_PRESSURE_LEFT,
    PSC_PRESSURE_UP,
    PSC_PRESSURE_DOWN,
    PSC_PRESSURE_TRIANGLE,
    PSC_PRESSURE_CIRCLE,
    PSC_PRESSURE_CROSS,
    PSC_PRESSURE_SQUARE,
    PSC_PRESSURE_L1,
    PSC_PRESSURE_R1,
    PSC_PRESSURE_L2,
    PSC_PRESSURE_R2,
    PSC_PRESSURE_COUNT
} psc_pressure_idx_t;

typedef struct
{
    bool is_connected;
    psc_type_t type;
    uint16_t buttons;
    uint8_t lx, ly, rx, ry;
    uint8_t pressure[PSC_PRESSURE_COUNT];
} psc_state_t;

void psc_init(void);
void psc_update(void);
void psc_set_rumble(uint8_t small_motor, uint8_t large_motor);
const psc_state_t *psc_get_state(void);

#endif //PSC_DRIVER_H
