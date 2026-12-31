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
    PSC_TYPE_UNKNOWN,
    PSC_TYPE_COUNT
} psc_type_t;

typedef uint16_t psc_button_mask_t;

#define PSC_BUTTON_MASK_SELECT   ((uint16_t)(1u << 0u))
#define PSC_BUTTON_MASK_L3       ((uint16_t)(1u << 1u))
#define PSC_BUTTON_MASK_R3       ((uint16_t)(1u << 2u))
#define PSC_BUTTON_MASK_START    ((uint16_t)(1u << 3u))
#define PSC_BUTTON_MASK_UP       ((uint16_t)(1u << 4u))
#define PSC_BUTTON_MASK_RIGHT    ((uint16_t)(1u << 5u))
#define PSC_BUTTON_MASK_DOWN     ((uint16_t)(1u << 6u))
#define PSC_BUTTON_MASK_LEFT     ((uint16_t)(1u << 7u))
#define PSC_BUTTON_MASK_L2       ((uint16_t)(1u << 8u))
#define PSC_BUTTON_MASK_R2       ((uint16_t)(1u << 9u))
#define PSC_BUTTON_MASK_L1       ((uint16_t)(1u << 10u))
#define PSC_BUTTON_MASK_R1       ((uint16_t)(1u << 11u))
#define PSC_BUTTON_MASK_TRIANGLE ((uint16_t)(1u << 12u))
#define PSC_BUTTON_MASK_CIRCLE   ((uint16_t)(1u << 13u))
#define PSC_BUTTON_MASK_CROSS    ((uint16_t)(1u << 14u))
#define PSC_BUTTON_MASK_SQUARE   ((uint16_t)(1u << 15u))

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

#endif // PSC_DRIVER_H
