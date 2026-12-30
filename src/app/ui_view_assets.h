#ifndef UI_VIEW_ASSETS_H
#define UI_VIEW_ASSETS_H

#include "lcd_hd44780_driver.h"


static const uint8_t ui_char_triangle[LCD_CUSTOM_CHAR_ROWS] = {
    0x00u, 0x04u, 0x0Au, 0x0Au, 0x11u, 0x11u, 0x1Fu, 0x00u
};
static const uint8_t ui_char_square[LCD_CUSTOM_CHAR_ROWS] = {
    0x00u, 0x1Fu, 0x11u, 0x11u, 0x11u, 0x11u, 0x1Fu, 0x00u
};

#define UI_CHAR_SLOT_TRIANGLE            1u
#define UI_CHAR_SLOT_SQUARE              2u

#define UI_STRING_WELCOME_0              " \x01 O X \x02  PS1/2 "
#define UI_STRING_WELCOME_1              "ControllerTester"

#define UI_STRING_DISCONNECTED_0         " No Controller  "
#define UI_STRING_DISCONNECTED_1         " Connect PS Con "

#define UI_STRING_INFO_DIGITAL           "  PS1 Digital   "
#define UI_STRING_INFO_DUALSHOCK1        "  DualShock 1   "
#define UI_STRING_INFO_DUALSHOCK2        "  DualShock 2   "
#define UI_STRING_INFO_GUITAR_HERO       "  Guitar Hero   "
#define UI_STRING_INFO_UNKNOWN           " Unknown Device "
#define UI_STRING_INFO_ROW_1             "Ready [DOWN/UP] "

#define UI_STRING_BUTTONS_PATTERN        "Buttons: 0x%04X "
#define UI_STRING_BUTTONS_NONE           "None            "
#define UI_STRING_BUTTONS_SELECT         "SELECT          "
#define UI_STRING_BUTTONS_L3             "L3              "
#define UI_STRING_BUTTONS_R3             "R3              "
#define UI_STRING_BUTTONS_START          "START           "
#define UI_STRING_BUTTONS_UP             "UP              "
#define UI_STRING_BUTTONS_RIGHT          "RIGHT           "
#define UI_STRING_BUTTONS_DOWN           "DOWN            "
#define UI_STRING_BUTTONS_LEFT           "LEFT            "
#define UI_STRING_BUTTONS_L2             "L2              "
#define UI_STRING_BUTTONS_R2             "R2              "
#define UI_STRING_BUTTONS_L1             "L1              "
#define UI_STRING_BUTTONS_R1             "R1              "
#define UI_STRING_BUTTONS_TRIANGLE       "\x01 TRIANGLE      "
#define UI_STRING_BUTTONS_CIRCLE         "O CIRCLE        "
#define UI_STRING_BUTTONS_CROSS          "X CROSS         "
#define UI_STRING_BUTTONS_SQUARE         "\x02 SQUARE        "

#define UI_STRING_STICKS_ROW_0_PATTERN   " L: 0x%02X, 0x%02X  "
#define UI_STRING_STICKS_ROW_1_PATTERN   " R: 0x%02X, 0x%02X  "
#define UI_STRING_STICKS_GH_ROW_0        " Guitar Whammy  "
#define UI_STRING_STICKS_GH_PATTERN      "  Whammy: 0x%02X  "

#define UI_STRING_PRESSURE_P0_R0_PATTERN "U:%02X   D:%02X     "
#define UI_STRING_PRESSURE_P0_R1_PATTERN "L:%02X   R:%02X     "
#define UI_STRING_PRESSURE_P1_R0_PATTERN "\x01:%02X   O:%02X     "
#define UI_STRING_PRESSURE_P1_R1_PATTERN "X:%02X   \x02:%02X     "
#define UI_STRING_PRESSURE_P2_R0_PATTERN "L1:%02X  R1:%02X    "
#define UI_STRING_PRESSURE_P2_R1_PATTERN "L2:%02X  R2:%02X    "

#define UI_STRING_RUMBLE_ROW_0           "  Rumble Test   "
#define UI_STRING_RUMBLE_OFF             "Mode: OFF [SEL] "
#define UI_STRING_RUMBLE_SMALL           "Mode: SM [SEL]  "
#define UI_STRING_RUMBLE_LARGE           "Mode: LG [SEL]  "
#define UI_STRING_RUMBLE_BOTH            "Mode: ALL [SEL] "

#endif // UI_VIEW_ASSETS_H
