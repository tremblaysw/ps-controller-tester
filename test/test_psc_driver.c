#include "app_config.h"
#include "mock_hal_gpio.h"
#include "mock_hal_spi.h"
#include "mock_hal_timer.h"
#include "psc_driver.h"
#include "unity.h"
#include <string.h>


#define PSX_ID              0x41u
#define DS_CONFIG_ID        0xF3u
#define DS1_ID              0x73u
#define DS2_ID              0x79u
#define HEADER_END          0x5Au
#define STICK_CENTER        0x80u
#define POLL_CMD            0x42u
#define CONFIG_MODE_CMD     0x43u
#define ANALOG_MODE_CMD     0x44u
#define ENABLE_RUMBLE_CMD   0x4Du
#define ENABLE_PRESSURE_CMD 0x4Fu
#define ACK_TIMEOUT_US      100u

void setUp(void)
{
    psc_init();
    mock_hal_gpio_reset();
    mock_hal_spi_reset();
    mock_hal_timer_reset();
}

void tearDown(void)
{
}

static void assert_psc_state(psc_state_t expected, const psc_state_t *actual)
{
    TEST_ASSERT_NOT_NULL(actual);
    TEST_ASSERT_TRUE(expected.is_connected == actual->is_connected);
    TEST_ASSERT_EQUAL_UINT8(expected.type, actual->type);
    TEST_ASSERT_EQUAL_UINT16(expected.buttons, actual->buttons);
    TEST_ASSERT_EQUAL_UINT8(expected.lx, actual->lx);
    TEST_ASSERT_EQUAL_UINT8(expected.ly, actual->ly);
    TEST_ASSERT_EQUAL_UINT8(expected.rx, actual->rx);
    TEST_ASSERT_EQUAL_UINT8(expected.ry, actual->ry);
    TEST_ASSERT_EQUAL_UINT8_ARRAY(expected.pressure, actual->pressure, PSC_PRESSURE_COUNT);
}

static psc_state_t make_clean_psc_state(void)
{
    return (psc_state_t){
        .is_connected = false,
        .type = PSC_TYPE_NONE,
        .buttons = 0u,
        .lx = STICK_CENTER,
        .ly = STICK_CENTER,
        .rx = STICK_CENTER,
        .ry = STICK_CENTER,
        .pressure = { 0u }
    };
}

static void assert_psc_state_clean(const psc_state_t *state)
{
    assert_psc_state(make_clean_psc_state(), state);
}

static void complete_dualshock_discovery(const uint8_t *final_poll_rx, uint8_t final_length)
{
    uint8_t initial_poll_rx[] = { 0xFFu, PSX_ID, HEADER_END, 0xFFu, 0xFFu };
    uint8_t config_mode_rx[] = { 0xFFu, DS_CONFIG_ID, HEADER_END, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u };

    mock_hal_gpio_set_pin(HAL_PIN_PSC_ACK, HAL_GPIO_LOW);

    mock_hal_spi_set_rx_data(initial_poll_rx, PSC_PACKET_LENGTH_DIGITAL);
    psc_update();

    mock_hal_spi_set_rx_data(config_mode_rx, PSC_PACKET_LENGTH_ANALOG);
    for (uint8_t i = 1u; i < 6u; i++) { psc_update(); }

    mock_hal_spi_reset();
    mock_hal_spi_set_rx_data(final_poll_rx, final_length);
    psc_update();
}

void test_psc_driver_init_sets_att_high_resets_state_to_disconnected(void)
{
    psc_init();

    TEST_ASSERT_EQUAL_INT(HAL_GPIO_HIGH, hal_gpio_read(HAL_PIN_PSC_ATT));

    assert_psc_state_clean(psc_get_state());
}

void test_psc_driver_update_configures_spi_lsb_first_mode_3_and_prescaler_64(void)
{
    psc_update();

    hal_spi_config_t actual_config = mock_hal_spi_get_last_config();
    TEST_ASSERT_EQUAL_INT(HAL_SPI_PRESCALER_64, actual_config.prescaler);
    TEST_ASSERT_EQUAL_INT(HAL_SPI_ORDER_LSB, actual_config.data_order);
    TEST_ASSERT_EQUAL_INT(HAL_SPI_MODE_3, actual_config.mode);
}

void test_psc_driver_update_sets_att_low_during_transfer_and_high_after(void)
{
    uint8_t rx_data[] = { 0xFFu, PSX_ID, HEADER_END, 0xFFu, 0xFFu };
    mock_hal_gpio_set_pin(HAL_PIN_PSC_ACK, HAL_GPIO_LOW);
    mock_hal_spi_set_rx_data(rx_data, PSC_PACKET_LENGTH_DIGITAL);

    psc_update();

    TEST_ASSERT_EQUAL_UINT8(2u, mock_hal_gpio_get_write_count());

    hal_gpio_pin_t pin;
    hal_gpio_state_t state;

    mock_hal_gpio_get_write_entry(0u, &pin, &state);
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_PSC_ATT, pin);
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_LOW, state);

    mock_hal_gpio_get_write_entry(1u, &pin, &state);
    TEST_ASSERT_EQUAL_UINT8(HAL_PIN_PSC_ATT, pin);
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_HIGH, state);

    TEST_ASSERT_EQUAL_UINT8(PSC_PACKET_LENGTH_DIGITAL, mock_hal_spi_get_tx_count());
}

void test_psc_driver_update_aborts_cleanly_when_ack_times_out(void)
{
    psc_update();
    TEST_ASSERT_EQUAL_UINT8(HAL_GPIO_HIGH, hal_gpio_read(HAL_PIN_PSC_ATT));
    TEST_ASSERT_EQUAL_UINT8(1u, mock_hal_spi_get_tx_count());

    assert_psc_state_clean(psc_get_state());

    TEST_ASSERT_GREATER_OR_EQUAL(ACK_TIMEOUT_US, mock_hal_timer_get_total_delay_us());
}

void test_psc_driver_update_marks_disconnected_when_controller_unplugged_mid_session(void)
{
    uint8_t rx_data[] = { 0xFFu, PSX_ID, HEADER_END, 0xFFu, 0xFFu };
    mock_hal_gpio_set_pin(HAL_PIN_PSC_ACK, HAL_GPIO_LOW);
    mock_hal_spi_set_rx_data(rx_data, PSC_PACKET_LENGTH_DIGITAL);

    psc_update();
    psc_update();

    const psc_state_t *state = psc_get_state();
    TEST_ASSERT_NOT_NULL(state);
    TEST_ASSERT_TRUE(state->is_connected);
    TEST_ASSERT_NOT_EQUAL_UINT8(PSC_TYPE_NONE, state->type);

    mock_hal_gpio_set_pin(HAL_PIN_PSC_ACK, HAL_GPIO_HIGH);
    mock_hal_timer_advance_ms(PSC_DISCONNECT_TIMEOUT_MS);
    psc_update();

    assert_psc_state_clean(state);
}

void test_psc_driver_discovers_ps1_digital_and_parses_active_low_buttons(void)
{
    uint16_t button_mask = 0xFFFFu & ~(PSC_BUTTON_MASK_START | PSC_BUTTON_MASK_CROSS);
    uint8_t rx_data[] = {
        0xFFu, PSX_ID, HEADER_END,
        (uint8_t)(0xFFu & button_mask),
        (uint8_t)(0xFFu & (button_mask >> 8u))
    };

    mock_hal_gpio_set_pin(HAL_PIN_PSC_ACK, HAL_GPIO_LOW);
    mock_hal_spi_set_rx_data(rx_data, PSC_PACKET_LENGTH_DIGITAL);

    psc_update();
    psc_update();

    const psc_state_t *state = psc_get_state();
    psc_state_t expected_state = make_clean_psc_state();
    expected_state.is_connected = true;
    expected_state.type = PSC_TYPE_DIGITAL;
    expected_state.buttons = (uint16_t)~button_mask;

    assert_psc_state(expected_state, state);

    button_mask = 0xFFFFu & ~(PSC_BUTTON_MASK_L3 | PSC_BUTTON_MASK_UP | PSC_BUTTON_MASK_TRIANGLE);
    rx_data[3u] = (uint8_t)(0xFFu & button_mask);
    rx_data[4u] = (uint8_t)(0xFFu & (button_mask >> 8u));

    mock_hal_spi_reset();
    mock_hal_spi_set_rx_data(rx_data, PSC_PACKET_LENGTH_DIGITAL);

    psc_update();
    state = psc_get_state();
    expected_state.buttons = (uint16_t)~button_mask;

    assert_psc_state(expected_state, state);
    TEST_ASSERT_EQUAL_UINT8(POLL_CMD, mock_hal_spi_get_tx_byte(1u));
}

void test_psc_driver_steps_through_dualshock_config_sequence(void)
{
    uint8_t initial_poll_rx[] = { 0xFFu, PSX_ID, HEADER_END, 0xFFu, 0xFFu };
    uint8_t config_mode_rx[] = { 0xFFu, DS_CONFIG_ID, HEADER_END, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u };
    uint8_t analog_poll_rx[] = { 0xFFu, DS1_ID, HEADER_END, 0xFFu, 0xFFu, STICK_CENTER, STICK_CENTER, STICK_CENTER, STICK_CENTER };

    mock_hal_gpio_set_pin(HAL_PIN_PSC_ACK, HAL_GPIO_LOW);

    // initial probe
    mock_hal_spi_set_rx_data(initial_poll_rx, PSC_PACKET_LENGTH_DIGITAL);
    psc_update();

    TEST_ASSERT_EQUAL_HEX8(POLL_CMD, mock_hal_spi_get_tx_byte(1u));

    // enter config mode
    mock_hal_spi_reset();
    mock_hal_spi_set_rx_data(config_mode_rx, PSC_PACKET_LENGTH_ANALOG);
    psc_update();
    TEST_ASSERT_EQUAL_HEX8(CONFIG_MODE_CMD, mock_hal_spi_get_tx_byte(1u));
    TEST_ASSERT_EQUAL_HEX8(0x01u, mock_hal_spi_get_tx_byte(3u));

    // enable and lock analog mode
    mock_hal_spi_reset();
    mock_hal_spi_set_rx_data(config_mode_rx, PSC_PACKET_LENGTH_ANALOG);
    psc_update();
    TEST_ASSERT_EQUAL_HEX8(ANALOG_MODE_CMD, mock_hal_spi_get_tx_byte(1u));
    TEST_ASSERT_EQUAL_HEX8(0x01u, mock_hal_spi_get_tx_byte(3u));
    TEST_ASSERT_EQUAL_HEX8(0x03u, mock_hal_spi_get_tx_byte(4u));

    // enable rumble motors
    mock_hal_spi_reset();
    mock_hal_spi_set_rx_data(config_mode_rx, PSC_PACKET_LENGTH_ANALOG);
    psc_update();
    TEST_ASSERT_EQUAL_HEX8(ENABLE_RUMBLE_CMD, mock_hal_spi_get_tx_byte(1u));
    TEST_ASSERT_EQUAL_HEX8(0x00u, mock_hal_spi_get_tx_byte(3u));
    TEST_ASSERT_EQUAL_HEX8(0x01u, mock_hal_spi_get_tx_byte(4u));

    // enable all analog pressure bytes
    mock_hal_spi_reset();
    mock_hal_spi_set_rx_data(config_mode_rx, PSC_PACKET_LENGTH_ANALOG);
    psc_update();
    TEST_ASSERT_EQUAL_HEX8(ENABLE_PRESSURE_CMD, mock_hal_spi_get_tx_byte(1u));
    TEST_ASSERT_EQUAL_HEX8(0xFFu, mock_hal_spi_get_tx_byte(3u));
    TEST_ASSERT_EQUAL_HEX8(0xFFu, mock_hal_spi_get_tx_byte(4u));
    TEST_ASSERT_EQUAL_HEX8(0x03u, mock_hal_spi_get_tx_byte(5u));

    // exit config mode
    mock_hal_spi_reset();
    mock_hal_spi_set_rx_data(config_mode_rx, PSC_PACKET_LENGTH_ANALOG);
    psc_update();
    TEST_ASSERT_EQUAL_HEX8(CONFIG_MODE_CMD, mock_hal_spi_get_tx_byte(1u));
    TEST_ASSERT_EQUAL_HEX8(0x00u, mock_hal_spi_get_tx_byte(3u));

    // steady-state polling
    mock_hal_spi_reset();
    mock_hal_spi_set_rx_data(analog_poll_rx, PSC_PACKET_LENGTH_ANALOG);
    psc_update();
    TEST_ASSERT_EQUAL_HEX8(POLL_CMD, mock_hal_spi_get_tx_byte(1u));
}

void test_psc_driver_discovers_dualshock1_and_parses_analog_sticks(void)
{
    uint8_t lx = 0x55u, ly = 0xCCu, rx = 0x74u, ry = 0x3Bu;
    uint8_t rx_data[] = {
        0xFFu, DS1_ID, HEADER_END, 0xFFu, 0xFFu,
        rx, ry, lx, ly
    };

    complete_dualshock_discovery(rx_data, PSC_PACKET_LENGTH_ANALOG);

    const psc_state_t *state = psc_get_state();
    psc_state_t expected_state = {
        .is_connected = true,
        .type = PSC_TYPE_DUALSHOCK1,
        .buttons = 0x0000u,
        .lx = lx,
        .ly = ly,
        .rx = rx,
        .ry = ry,
        .pressure = { 0u }
    };

    assert_psc_state(expected_state, state);
}

void test_psc_driver_discovers_dualshock2_and_parses_analog_pressure_bytes(void)
{
    uint8_t pressures[] = {
        0x11u, 0x22u, 0x33u, 0x44u, 0x55u, 0x66u,
        0x77u, 0x88u, 0x99u, 0xAAu, 0xBBu, 0xCCu
    };
    uint8_t rx_data[PSC_PACKET_LENGTH_DS2_PRESSURE] = {
        0xFFu, DS2_ID, HEADER_END, 0xFFu, 0xFFu,
        STICK_CENTER, STICK_CENTER, STICK_CENTER, STICK_CENTER
    };
    memcpy(&rx_data[9u], pressures, PSC_PRESSURE_COUNT);

    complete_dualshock_discovery(rx_data, PSC_PACKET_LENGTH_DS2_PRESSURE);

    const psc_state_t *state = psc_get_state();
    psc_state_t expected_state = {
        .is_connected = true,
        .type = PSC_TYPE_DUALSHOCK2,
        .buttons = 0x0000u,
        .lx = STICK_CENTER,
        .ly = STICK_CENTER,
        .rx = STICK_CENTER,
        .ry = STICK_CENTER,
        .pressure = { 0u }
    };
    memcpy(expected_state.pressure, pressures, PSC_PRESSURE_COUNT);

    assert_psc_state(expected_state, state);
}

void test_psc_driver_identifies_guitar_hero_controller_from_signature(void)
{
    uint8_t lx = 0x7Fu, ly = 0x7Fu, rx = 0x3Fu, ry = 0x7Fu;
    uint16_t button_mask = 0xFFFFu & ~(PSC_BUTTON_MASK_LEFT);
    uint8_t rx_data[] = {
        0xFFu, DS1_ID, HEADER_END,
        (uint8_t)(0xFFu & button_mask),
        (uint8_t)(0xFFu & (button_mask >> 8u)),
        rx, ry, lx, ly
    };

    complete_dualshock_discovery(rx_data, PSC_PACKET_LENGTH_ANALOG);

    const psc_state_t *state = psc_get_state();
    psc_state_t expected_state = {
        .is_connected = true,
        .type = PSC_TYPE_GUITAR_HERO,
        .buttons = (uint16_t)~button_mask,
        .lx = lx,
        .ly = ly,
        .rx = rx,
        .ry = ry,
        .pressure = { 0u }
    };

    assert_psc_state(expected_state, state);
}

void test_psc_driver_sets_unknown_type_for_unrecognized_device_id(void)
{
    uint8_t rx_data[] = { 0xFFu, 0x12u, HEADER_END, 0xFFu, 0xFFu };

    mock_hal_gpio_set_pin(HAL_PIN_PSC_ACK, HAL_GPIO_LOW);
    mock_hal_spi_set_rx_data(rx_data, PSC_PACKET_LENGTH_DIGITAL);

    psc_update();
    psc_update();

    const psc_state_t *state = psc_get_state();
    psc_state_t expected_state = make_clean_psc_state();
    expected_state.is_connected = true;
    expected_state.type = PSC_TYPE_UNKNOWN;

    assert_psc_state(expected_state, state);
}

void test_psc_driver_set_rumble_sends_motor_values_in_poll_command(void)
{
    uint8_t ds1_poll_rx[] = { 0xFFu, DS1_ID, HEADER_END, 0xFFu, 0xFFu, STICK_CENTER, STICK_CENTER, STICK_CENTER, STICK_CENTER };
    uint8_t small_motor = 0x01u, large_motor = 0xC0u;

    complete_dualshock_discovery(ds1_poll_rx, PSC_PACKET_LENGTH_ANALOG);

    psc_set_rumble(small_motor, large_motor);

    mock_hal_spi_reset();
    mock_hal_spi_set_rx_data(ds1_poll_rx, PSC_PACKET_LENGTH_ANALOG);
    psc_update();

    TEST_ASSERT_EQUAL_HEX8(POLL_CMD, mock_hal_spi_get_tx_byte(1u));
    TEST_ASSERT_EQUAL_HEX8(small_motor, mock_hal_spi_get_tx_byte(3u));
    TEST_ASSERT_EQUAL_HEX8(large_motor, mock_hal_spi_get_tx_byte(4u));
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_psc_driver_init_sets_att_high_resets_state_to_disconnected);
    RUN_TEST(test_psc_driver_update_configures_spi_lsb_first_mode_3_and_prescaler_64);
    RUN_TEST(test_psc_driver_update_sets_att_low_during_transfer_and_high_after);
    RUN_TEST(test_psc_driver_update_aborts_cleanly_when_ack_times_out);
    RUN_TEST(test_psc_driver_update_marks_disconnected_when_controller_unplugged_mid_session);
    RUN_TEST(test_psc_driver_discovers_ps1_digital_and_parses_active_low_buttons);
    RUN_TEST(test_psc_driver_steps_through_dualshock_config_sequence);
    RUN_TEST(test_psc_driver_discovers_dualshock1_and_parses_analog_sticks);
    RUN_TEST(test_psc_driver_discovers_dualshock2_and_parses_analog_pressure_bytes);
    RUN_TEST(test_psc_driver_identifies_guitar_hero_controller_from_signature);
    RUN_TEST(test_psc_driver_sets_unknown_type_for_unrecognized_device_id);
    RUN_TEST(test_psc_driver_set_rumble_sends_motor_values_in_poll_command);

    return UNITY_END();
}
