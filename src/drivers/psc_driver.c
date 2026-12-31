#include "psc_driver.h"
#include "app_config.h"
#include "hal_gpio.h"
#include "hal_spi.h"
#include "hal_timer.h"
#include <string.h>


// timing & neutral defaults
#define PSC_ACK_TIMEOUT_US          100u
#define PSC_STICK_CENTER            0x80u
#define PSC_GH_AXIS_REST            0x7Fu

// bus address, header & device ids
#define PSC_ADDRESS_CONTROLLER      0x01u
#define PSC_HEADER_VALID            0x5Au
#define PSC_ID_DIGITAL              0x41u
#define PSC_ID_DUALSHOCK1           0x73u
#define PSC_ID_DUALSHOCK2           0x79u
#define PSC_ID_CONFIG_MODE          0xF3u

// protocol commands & args
#define PSC_CMD_POLL                0x42u
#define PSC_CMD_CONFIG_MODE         0x43u // byte 3: 0x01u = enter config, 0x00u = exit config
#define PSC_CMD_SET_ANALOG          0x44u
#define PSC_CMD_ENABLE_RUMBLE       0x4Du
#define PSC_CMD_ENABLE_PRESSURE     0x4Fu

#define PSC_TX_CONFIG_ENTER         0x01u
#define PSC_TX_CONFIG_EXIT          0x00u
#define PSC_TX_ANALOG_ENABLE        0x01u
#define PSC_TX_ANALOG_LOCK_BUTTON   0x03u
#define PSC_TX_RUMBLE_SMALL         0x00u
#define PSC_TX_RUMBLE_LARGE         0x01u
#define PSC_TX_PRESSURE_ALL_CH      0xFFu
#define PSC_TX_PRESSURE_ANALOG      0x03u

// tx packet indices
#define PSC_TX_INDEX_ADDR           0u
#define PSC_TX_INDEX_CMD            1u
#define PSC_TX_INDEX_CMD_ARG0       3u
#define PSC_TX_INDEX_CMD_ARG1       4u
#define PSC_TX_INDEX_CMD_ARG2       5u
#define PSC_TX_INDEX_RUMBLE_SM      3u
#define PSC_TX_INDEX_RUMBLE_LG      4u
#define PSC_TX_RUMBLE_UNMAPPED      0xFFu

// rx packet indices
#define PSC_RX_INDEX_ID             1u
#define PSC_RX_INDEX_HEADER         2u
#define PSC_RX_INDEX_BUTTON_LOW     3u
#define PSC_RX_INDEX_BUTTON_HIGH    4u
#define PSC_RX_INDEX_RX             5u
#define PSC_RX_INDEX_RY             6u
#define PSC_RX_INDEX_LX             7u
#define PSC_RX_INDEX_LY             8u
#define PSC_RX_INDEX_PRESSURE_START 9u

typedef enum
{
    PSC_STATE_PROBE,
    PSC_STATE_ENTER_CONFIG,
    PSC_STATE_SET_ANALOG,
    PSC_STATE_ENABLE_RUMBLE,
    PSC_STATE_ENABLE_PRESSURE,
    PSC_STATE_EXIT_CONFIG,
    PSC_STATE_POLL
} psc_discovery_state_t;

static psc_state_t psc_state = { 0u };
static psc_discovery_state_t discovery_state = PSC_STATE_PROBE;
static uint8_t rumble_small;
static uint8_t rumble_large;
static uint32_t last_valid_rx_ms;
static const hal_spi_config_t spi_config = {
    .prescaler = HAL_SPI_PRESCALER_64,
    .data_order = HAL_SPI_ORDER_LSB,
    .mode = HAL_SPI_MODE_3
};

static void psc_state_reset(void)
{
    psc_state = (psc_state_t){
        .is_connected = false,
        .type = PSC_TYPE_NONE,
        .buttons = 0x0000u,
        .lx = PSC_STICK_CENTER,
        .ly = PSC_STICK_CENTER,
        .rx = PSC_STICK_CENTER,
        .ry = PSC_STICK_CENTER,
        .pressure = { 0u }
    };
}

static uint8_t psc_transfer_packet(uint8_t *data, uint8_t length)
{
    if (!data || length == 0u) { return 0u; }

    hal_spi_configure(&spi_config);
    hal_gpio_write(HAL_PIN_PSC_ATT, HAL_GPIO_LOW);

    uint8_t tx_count;

    for (tx_count = 0u; tx_count < length; tx_count++)
    {
        data[tx_count] = hal_spi_transfer(data[tx_count]);

        if (tx_count < (length - 1u))
        {
            uint8_t ack_us;
            for (ack_us = PSC_ACK_TIMEOUT_US; ack_us > 0u; ack_us--)
            {
                if (hal_gpio_read(HAL_PIN_PSC_ACK) == HAL_GPIO_LOW) { break; }
                hal_timer_delay_us(1u);
            }

            if (ack_us == 0u)
            {
                tx_count++;
                break;
            }
        }
    }

    hal_gpio_write(HAL_PIN_PSC_ATT, HAL_GPIO_HIGH);
    return tx_count;
}

static void psc_handle_comm_error(void)
{
    uint32_t now_ms = hal_timer_get_ms();

    if (!psc_state.is_connected || ((now_ms - last_valid_rx_ms) >= PSC_DISCONNECT_TIMEOUT_MS))
    {
        psc_state_reset();
        discovery_state = PSC_STATE_PROBE;
    }
}

static bool psc_exchange_packet(uint8_t *data, uint8_t length)
{
    uint8_t rx_count = psc_transfer_packet(data, length);
    if (rx_count != length || data[PSC_RX_INDEX_HEADER] != PSC_HEADER_VALID)
    {
        psc_handle_comm_error();
        return false;
    }

    last_valid_rx_ms = hal_timer_get_ms();
    return true;
}

static void psc_parse_active_low_buttons(const uint8_t *data)
{
    uint8_t buttons_high = data[PSC_RX_INDEX_BUTTON_HIGH];
    uint8_t buttons_low = data[PSC_RX_INDEX_BUTTON_LOW];
    psc_state.buttons = ~(((uint16_t)buttons_high << 8u) | buttons_low);
}

static void psc_parse_analog_sticks(const uint8_t *data)
{
    psc_state.rx = data[PSC_RX_INDEX_RX];
    psc_state.ry = data[PSC_RX_INDEX_RY];
    psc_state.lx = data[PSC_RX_INDEX_LX];
    psc_state.ly = data[PSC_RX_INDEX_LY];
}

static void psc_parse_pressure_channels(const uint8_t *data)
{
    memcpy(psc_state.pressure, &data[PSC_RX_INDEX_PRESSURE_START], PSC_PRESSURE_COUNT);
}

static void psc_parse_response(const uint8_t *data, uint8_t length)
{
    if (!data || length <= PSC_RX_INDEX_ID) { return; }

    psc_state.is_connected = true;

    switch (data[PSC_RX_INDEX_ID])
    {
    case PSC_ID_DIGITAL:
        if (length < PSC_PACKET_LENGTH_DIGITAL)
        {
            psc_state.type = PSC_TYPE_UNKNOWN;
            return;
        }

        psc_state.type = PSC_TYPE_DIGITAL;
        psc_parse_active_low_buttons(data);

        break;

    case PSC_ID_DUALSHOCK1:
        if (length < PSC_PACKET_LENGTH_ANALOG)
        {
            psc_state.type = PSC_TYPE_UNKNOWN;
            return;
        }

        psc_parse_active_low_buttons(data);
        psc_parse_analog_sticks(data);

        if ((psc_state.buttons & PSC_BUTTON_MASK_LEFT) && psc_state.ry == PSC_GH_AXIS_REST && psc_state.lx == PSC_GH_AXIS_REST && psc_state.ly == PSC_GH_AXIS_REST)
        {
            psc_state.type = PSC_TYPE_GUITAR_HERO;
        }
        else
        {
            psc_state.type = PSC_TYPE_DUALSHOCK1;
        }

        break;

    case PSC_ID_DUALSHOCK2:
        if (length < PSC_PACKET_LENGTH_DS2_PRESSURE)
        {
            psc_state.type = PSC_TYPE_UNKNOWN;
            return;
        }

        psc_state.type = PSC_TYPE_DUALSHOCK2;
        psc_parse_active_low_buttons(data);
        psc_parse_analog_sticks(data);
        psc_parse_pressure_channels(data);

        break;

    default:
        psc_state.type = PSC_TYPE_UNKNOWN;
        break;
    }
}

void psc_init(void)
{
    hal_gpio_write(HAL_PIN_PSC_ATT, HAL_GPIO_HIGH);

    psc_state_reset();

    discovery_state = PSC_STATE_PROBE;
    rumble_small = 0u;
    rumble_large = 0u;
    last_valid_rx_ms = 0u;
}

void psc_update(void)
{
    uint8_t packet[PSC_PACKET_LENGTH_DS2_PRESSURE] = { 0u };
    uint8_t packet_length = 0u;

    switch (discovery_state)
    {
    case PSC_STATE_PROBE:
        packet[PSC_TX_INDEX_ADDR] = PSC_ADDRESS_CONTROLLER;
        packet[PSC_TX_INDEX_CMD] = PSC_CMD_POLL;
        packet_length = PSC_PACKET_LENGTH_DIGITAL;

        if (psc_exchange_packet(packet, packet_length))
        {
            discovery_state = PSC_STATE_ENTER_CONFIG;
        }

        break;

    case PSC_STATE_ENTER_CONFIG:
        packet[PSC_TX_INDEX_ADDR] = PSC_ADDRESS_CONTROLLER;
        packet[PSC_TX_INDEX_CMD] = PSC_CMD_CONFIG_MODE;
        packet[PSC_TX_INDEX_CMD_ARG0] = PSC_TX_CONFIG_ENTER;
        packet_length = PSC_PACKET_LENGTH_ANALOG;

        if (psc_exchange_packet(packet, packet_length))
        {
            if (packet[PSC_RX_INDEX_ID] == PSC_ID_CONFIG_MODE)
            {
                discovery_state = PSC_STATE_SET_ANALOG;
            }
            else
            {
                discovery_state = PSC_STATE_POLL;
                psc_parse_response(packet, packet_length);
            }
        }

        break;

    case PSC_STATE_SET_ANALOG:
        packet[PSC_TX_INDEX_ADDR] = PSC_ADDRESS_CONTROLLER;
        packet[PSC_TX_INDEX_CMD] = PSC_CMD_SET_ANALOG;
        packet[PSC_TX_INDEX_CMD_ARG0] = PSC_TX_ANALOG_ENABLE;
        packet[PSC_TX_INDEX_CMD_ARG1] = PSC_TX_ANALOG_LOCK_BUTTON;
        packet_length = PSC_PACKET_LENGTH_ANALOG;

        if (psc_exchange_packet(packet, packet_length))
        {
            discovery_state = PSC_STATE_ENABLE_RUMBLE;
        }

        break;

    case PSC_STATE_ENABLE_RUMBLE:
        packet[PSC_TX_INDEX_ADDR] = PSC_ADDRESS_CONTROLLER;
        packet[PSC_TX_INDEX_CMD] = PSC_CMD_ENABLE_RUMBLE;
        packet[PSC_TX_INDEX_CMD_ARG0] = PSC_TX_RUMBLE_SMALL;
        packet[PSC_TX_INDEX_CMD_ARG1] = PSC_TX_RUMBLE_LARGE;
        packet_length = PSC_PACKET_LENGTH_ANALOG;

        for (uint8_t i = PSC_TX_INDEX_CMD_ARG1 + 1u; i < packet_length; i++)
        {
            packet[i] = PSC_TX_RUMBLE_UNMAPPED;
        }

        if (psc_exchange_packet(packet, packet_length))
        {
            discovery_state = PSC_STATE_ENABLE_PRESSURE;
        }

        break;

    case PSC_STATE_ENABLE_PRESSURE:
        packet[PSC_TX_INDEX_ADDR] = PSC_ADDRESS_CONTROLLER;
        packet[PSC_TX_INDEX_CMD] = PSC_CMD_ENABLE_PRESSURE;
        packet[PSC_TX_INDEX_CMD_ARG0] = PSC_TX_PRESSURE_ALL_CH;
        packet[PSC_TX_INDEX_CMD_ARG1] = PSC_TX_PRESSURE_ALL_CH;
        packet[PSC_TX_INDEX_CMD_ARG2] = PSC_TX_PRESSURE_ANALOG;
        packet_length = PSC_PACKET_LENGTH_ANALOG;

        if (psc_exchange_packet(packet, packet_length))
        {
            discovery_state = PSC_STATE_EXIT_CONFIG;
        }

        break;

    case PSC_STATE_EXIT_CONFIG:
        packet[PSC_TX_INDEX_ADDR] = PSC_ADDRESS_CONTROLLER;
        packet[PSC_TX_INDEX_CMD] = PSC_CMD_CONFIG_MODE;
        packet[PSC_TX_INDEX_CMD_ARG0] = PSC_TX_CONFIG_EXIT;
        packet_length = PSC_PACKET_LENGTH_ANALOG;

        for (uint8_t i = PSC_TX_INDEX_CMD_ARG0 + 1u; i < packet_length; i++)
        {
            packet[i] = PSC_HEADER_VALID;
        }

        if (psc_exchange_packet(packet, packet_length))
        {
            discovery_state = PSC_STATE_POLL;
        }

        break;

    case PSC_STATE_POLL:
        packet[PSC_TX_INDEX_ADDR] = PSC_ADDRESS_CONTROLLER;
        packet[PSC_TX_INDEX_CMD] = PSC_CMD_POLL;
        packet[PSC_TX_INDEX_RUMBLE_SM] = rumble_small;
        packet[PSC_TX_INDEX_RUMBLE_LG] = rumble_large;

        switch (psc_state.type)
        {
        default:
        case PSC_TYPE_DIGITAL:
        case PSC_TYPE_UNKNOWN:
            packet_length = PSC_PACKET_LENGTH_DIGITAL;
            break;

        case PSC_TYPE_DUALSHOCK1:
        case PSC_TYPE_GUITAR_HERO:
            packet_length = PSC_PACKET_LENGTH_ANALOG;
            break;

        case PSC_TYPE_DUALSHOCK2:
        case PSC_TYPE_NONE:
            packet_length = PSC_PACKET_LENGTH_DS2_PRESSURE;
            break;
        }

        if (psc_exchange_packet(packet, packet_length))
        {
            psc_parse_response(packet, packet_length);
        }

        break;
    default:
        break;
    }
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
