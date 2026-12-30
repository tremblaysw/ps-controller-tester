#include "mock_psc_driver.h"


static psc_state_t psc_state;
static bool was_init_called;
static uint16_t update_count;
static uint8_t rumble_small;
static uint8_t rumble_large;

static psc_state_t get_default_psc_state(void)
{
    return (psc_state_t){
        .is_connected = false,
        .type = PSC_TYPE_NONE,
        .buttons = 0u,
        .lx = 0x80u,
        .ly = 0x80u,
        .rx = 0x80u,
        .ry = 0x80u,
        .pressure = { 0u }
    };
}

void psc_init(void)
{
    psc_state = get_default_psc_state();
    rumble_small = 0u;
    rumble_large = 0u;
    was_init_called = true;
}

void psc_update(void)
{
    update_count++;
}

void psc_set_rumble(uint8_t small_motor, uint8_t large_motor)
{
    rumble_small = small_motor;
    rumble_large = large_motor;
}

const psc_state_t *psc_get_state(void)
{
    return &psc_state;
}

void mock_psc_reset(void)
{
    psc_state = get_default_psc_state();
    was_init_called = false;
    update_count = 0u;
    rumble_small = 0u;
    rumble_large = 0u;
}

void mock_psc_set_state(const psc_state_t *state)
{
    if (!state) { return; }

    psc_state = *state;
}

bool mock_psc_was_init_called(void)
{
    return was_init_called;
}

uint16_t mock_psc_get_update_count(void)
{
    return update_count;
}

uint8_t mock_psc_get_rumble_small(void)
{
    return rumble_small;
}

uint8_t mock_psc_get_rumble_large(void)
{
    return rumble_large;
}
