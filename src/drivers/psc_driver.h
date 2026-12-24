#ifndef PSC_DRIVER_H
#define PSC_DRIVER_H

#include "port.h"


typedef enum
{
    PSC_TYPE_NONE = 0u,
    PSC_TYPE_DIGITAL,
    PSC_TYPE_DUALSHOCK1,
    PSC_TYPE_DUALSHOCK2,
    PSC_TYPE_GUITAR_HERO,
    PSC_TYPE_UNKNOWN

} psc_type_t;

typedef enum
{
    PSC_BTN_MASK_SELECT   = 1u << 0,
    PSC_BTN_MASK_L3       = 1u << 1,
    PSC_BTN_MASK_R3       = 1u << 2,
    PSC_BTN_MASK_START    = 1u << 3,
    PSC_BTN_MASK_UP       = 1u << 4,
    PSC_BTN_MASK_RIGHT    = 1u << 5,
    PSC_BTN_MASK_DOWN     = 1u << 6,
    PSC_BTN_MASK_LEFT     = 1u << 7,
    PSC_BTN_MASK_L2       = 1u << 8,
    PSC_BTN_MASK_R2       = 1u << 9,
    PSC_BTN_MASK_L1       = 1u << 10,
    PSC_BTN_MASK_R1       = 1u << 11,
    PSC_BTN_MASK_TRIANGLE = 1u << 12,
    PSC_BTN_MASK_CIRCLE   = 1u << 13,
    PSC_BTN_MASK_CROSS    = 1u << 14,
    PSC_BTN_MASK_SQUARE   = 1u << 15
} psc_button_mask_t;

typedef enum
{
    PSC_PRESSURE_RIGHT = 0u,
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
