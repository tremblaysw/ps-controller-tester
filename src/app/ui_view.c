#include "ui_view.h"
#include "app_config.h"
#include "lcd_hd44780_driver.h"
#include "ui_view_assets.h"
#include <string.h>


static char prev_rows[LCD_ROWS][LCD_COLS] = { 0u };
static char next_rows[LCD_ROWS][LCD_COLS + 1u] = { 0u };

static void write_hex_u8(char *dest, uint8_t value)
{
    static const char hex_chars[] = "0123456789ABCDEF";

    dest[0u] = hex_chars[(value >> 4u) & 0x0Fu];
    dest[1u] = hex_chars[value & 0x0Fu];
}

static void write_hex_u16(char *dest, uint16_t value)
{
    write_hex_u8(dest, (uint8_t)(value >> 8u));
    write_hex_u8(&dest[2u], (uint8_t)(value & 0xFFu));
}

static void write_to_lcd(void)
{
    for (uint8_t row = 0u; row < LCD_ROWS; row++)
    {
        if (memcmp(prev_rows[row], next_rows[row], LCD_COLS))
        {
            lcd_set_cursor(row, 0u);
            lcd_puts(next_rows[row]);
            memcpy(prev_rows[row], next_rows[row], LCD_COLS);
        }
    }
}

static void set_next_rows(const char row_0[LCD_COLS + 1u], const char row_1[LCD_COLS + 1u])
{
    memcpy(next_rows[0u], row_0, LCD_COLS + 1u);
    memcpy(next_rows[1u], row_1, LCD_COLS + 1u);
}

static const char *get_first_pressed_button_label(uint16_t buttons)
{
    static const char *const button_labels[16u] = {
        [0u] = UI_STRING_BUTTONS_SELECT,    // 1u << 0u
        [1u] = UI_STRING_BUTTONS_L3,        // 1u << 1u
        [2u] = UI_STRING_BUTTONS_R3,        // 1u << 2u
        [3u] = UI_STRING_BUTTONS_START,     // 1u << 3u
        [4u] = UI_STRING_BUTTONS_UP,        // 1u << 4u
        [5u] = UI_STRING_BUTTONS_RIGHT,     // 1u << 5u
        [6u] = UI_STRING_BUTTONS_DOWN,      // 1u << 6u
        [7u] = UI_STRING_BUTTONS_LEFT,      // 1u << 7u
        [8u] = UI_STRING_BUTTONS_L2,        // 1u << 8u
        [9u] = UI_STRING_BUTTONS_R2,        // 1u << 9u
        [10u] = UI_STRING_BUTTONS_L1,       // 1u << 10u
        [11u] = UI_STRING_BUTTONS_R1,       // 1u << 11u
        [12u] = UI_STRING_BUTTONS_TRIANGLE, // 1u << 12u
        [13u] = UI_STRING_BUTTONS_CIRCLE,   // 1u << 13u
        [14u] = UI_STRING_BUTTONS_CROSS,    // 1u << 14u
        [15u] = UI_STRING_BUTTONS_SQUARE,   // 1u << 15u
    };

    for (uint8_t bit = 0u; bit < 16u; bit++)
    {
        if ((buttons & (uint16_t)(1u << bit)) != 0u)
        {
            return button_labels[bit];
        }
    }

    return UI_STRING_BUTTONS_NONE;
}

static const char *get_controller_type_label(psc_type_t type)
{
    switch (type)
    {
    case PSC_TYPE_DIGITAL:
        return UI_STRING_INFO_DIGITAL;

    case PSC_TYPE_GUITAR_HERO:
        return UI_STRING_INFO_GUITAR_HERO;

    case PSC_TYPE_DUALSHOCK1:
        return UI_STRING_INFO_DUALSHOCK1;

    case PSC_TYPE_DUALSHOCK2:
        return UI_STRING_INFO_DUALSHOCK2;

    case PSC_TYPE_UNKNOWN:
    default:
        return UI_STRING_INFO_UNKNOWN;
    }
}

static const char *get_rumble_mode_label(ui_rumble_mode_t mode)
{
    switch (mode)
    {
    case UI_RUMBLE_MODE_OFF:
    default:
        return UI_STRING_RUMBLE_OFF;

    case UI_RUMBLE_MODE_SMALL:
        return UI_STRING_RUMBLE_SMALL;

    case UI_RUMBLE_MODE_LARGE:
        return UI_STRING_RUMBLE_LARGE;

    case UI_RUMBLE_MODE_BOTH:
        return UI_STRING_RUMBLE_BOTH;
    }
}

static void format_row(char dest[LCD_COLS + 1u], const char *pattern, const uint16_t *args, uint8_t arg_count)
{
    uint8_t dest_index = 0u;
    uint8_t arg_index = 0u;

    for (uint8_t i = 0u; pattern[i] != '\0' && dest_index < LCD_COLS; i++)
    {
        if (pattern[i] == '%' && arg_index < arg_count)
        {
            if (strncmp(&pattern[i], "%04X", 4u) == 0 && (dest_index + 4u) <= LCD_COLS)
            {
                write_hex_u16(&dest[dest_index], args[arg_index++]);
                dest_index += 4u;
                i += 3u;
                continue;
            }
            if (strncmp(&pattern[i], "%02X", 4u) == 0 && (dest_index + 2u) <= LCD_COLS)
            {
                write_hex_u8(&dest[dest_index], (uint8_t)args[arg_index++]);
                dest_index += 2u;
                i += 3u;
                continue;
            }
        }
        dest[dest_index++] = pattern[i];
    }

    while (dest_index < LCD_COLS)
    {
        dest[dest_index++] = ' ';
    }
    dest[LCD_COLS] = '\0';
}

void ui_view_init(void)
{
    memset(prev_rows, 0, sizeof(prev_rows));

    for (uint8_t row = 0u; row < LCD_ROWS; row++)
    {
        memset(next_rows[row], ' ', LCD_COLS);
        next_rows[row][LCD_COLS] = '\0';
    }

    lcd_create_char(UI_CHAR_SLOT_TRIANGLE, ui_char_triangle);
    lcd_create_char(UI_CHAR_SLOT_SQUARE, ui_char_square);
}

void ui_view_render(const ui_fsm_state_t *ui_state, const psc_state_t *psc_state)
{
    if (!ui_state || !psc_state)
    {
        set_next_rows(UI_STRING_DISCONNECTED_0, UI_STRING_DISCONNECTED_1);
        write_to_lcd();
        return;
    }

    char temp_row_0[LCD_COLS + 1u] = { 0u };
    char temp_row_1[LCD_COLS + 1u] = { 0u };

    switch (ui_state->active_screen)
    {
    default:
    case UI_SCREEN_WELCOME:
        set_next_rows(UI_STRING_WELCOME_0, UI_STRING_WELCOME_1);
        break;

    case UI_SCREEN_DISCONNECTED:
        set_next_rows(UI_STRING_DISCONNECTED_0, UI_STRING_DISCONNECTED_1);
        break;

    case UI_SCREEN_INFO:
        set_next_rows(get_controller_type_label(psc_state->type), UI_STRING_INFO_ROW_1);
        break;

    case UI_SCREEN_BUTTONS:
        format_row(temp_row_0, UI_STRING_BUTTONS_PATTERN, &psc_state->buttons, 1u);
        set_next_rows(temp_row_0, get_first_pressed_button_label(psc_state->buttons));
        break;

    case UI_SCREEN_STICKS:
        if (psc_state->type == PSC_TYPE_GUITAR_HERO)
        {
            uint16_t whammy_axis[] = { psc_state->rx };
            format_row(temp_row_1, UI_STRING_STICKS_GH_PATTERN, whammy_axis, 1u);
            set_next_rows(UI_STRING_STICKS_GH_ROW_0, temp_row_1);
        }
        else
        {
            uint16_t axes[] = { psc_state->lx, psc_state->ly, psc_state->rx, psc_state->ry };
            format_row(temp_row_0, UI_STRING_STICKS_ROW_0_PATTERN, axes, 2u);
            format_row(temp_row_1, UI_STRING_STICKS_ROW_1_PATTERN, &axes[2u], 2u);
            set_next_rows(temp_row_0, temp_row_1);
        }
        break;

    case UI_SCREEN_PRESSURE:
    {
        uint16_t pressure_args[4u];

        switch (ui_state->sub_page)
        {
        case 0u:
            pressure_args[0u] = psc_state->pressure[PSC_PRESSURE_UP];
            pressure_args[1u] = psc_state->pressure[PSC_PRESSURE_DOWN];
            pressure_args[2u] = psc_state->pressure[PSC_PRESSURE_LEFT];
            pressure_args[3u] = psc_state->pressure[PSC_PRESSURE_RIGHT];

            format_row(temp_row_0, UI_STRING_PRESSURE_P0_R0_PATTERN, pressure_args, 2u);
            format_row(temp_row_1, UI_STRING_PRESSURE_P0_R1_PATTERN, &pressure_args[2u], 2u);
            break;

        case 1u:
            pressure_args[0u] = psc_state->pressure[PSC_PRESSURE_TRIANGLE];
            pressure_args[1u] = psc_state->pressure[PSC_PRESSURE_CIRCLE];
            pressure_args[2u] = psc_state->pressure[PSC_PRESSURE_CROSS];
            pressure_args[3u] = psc_state->pressure[PSC_PRESSURE_SQUARE];

            format_row(temp_row_0, UI_STRING_PRESSURE_P1_R0_PATTERN, pressure_args, 2u);
            format_row(temp_row_1, UI_STRING_PRESSURE_P1_R1_PATTERN, &pressure_args[2u], 2u);
            break;

        case 2u:
            pressure_args[0u] = psc_state->pressure[PSC_PRESSURE_L1];
            pressure_args[1u] = psc_state->pressure[PSC_PRESSURE_R1];
            pressure_args[2u] = psc_state->pressure[PSC_PRESSURE_L2];
            pressure_args[3u] = psc_state->pressure[PSC_PRESSURE_R2];

            format_row(temp_row_0, UI_STRING_PRESSURE_P2_R0_PATTERN, pressure_args, 2u);
            format_row(temp_row_1, UI_STRING_PRESSURE_P2_R1_PATTERN, &pressure_args[2u], 2u);
            break;
        }

        set_next_rows(temp_row_0, temp_row_1);
        break;
    }

    case UI_SCREEN_RUMBLE:
        set_next_rows(UI_STRING_RUMBLE_ROW_0, get_rumble_mode_label(ui_state->rumble_mode));
        break;
    }

    write_to_lcd();
}
