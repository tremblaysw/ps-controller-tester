#ifndef APP_CONFIG_H
#define APP_CONFIG_H

// task scheduling intervals
#define BTN_POLL_INTERVAL_MS        10U
#define PSC_POLL_INTERVAL_MS        16U
#define LCD_REFRESH_INTERVAL_MS     50U

#define BTN_DEBOUNCE_SAMPLES        3U

// ui & fsm timeouts
#define WELCOME_SCREEN_DURATION_MS  2000U
#define PSC_DISCONNECT_TIMEOUT_MS   250U

// device dimentions & buffers
#define LCD_ROWS                    2U
#define LCD_COLS                    16U

// ps controller packet sizes (3-byte header + N-byte payload)
#define PSC_PKT_LEN_DIGITAL         5U      // 3 + 2 bytes (ID 0x41)
#define PSC_PKT_LEN_ANALOG          9U      // 3 + 6 bytes (ID 0x73)
#define PSC_PKT_LEN_DS2_PRESSURE     21U     // 3 + 18 bytes (ID 0x79)
#define PSC_MAX_PACKET_BYTES        PSC_PKT_LEN_DS2_PRESSURE

#endif //APP_CONFIG_H
