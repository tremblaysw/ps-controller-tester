#ifndef APP_CONFIG_H
#define APP_CONFIG_H

// task scheduling intervals
#define BUTTON_POLL_INTERVAL_MS        10u
#define PSC_POLL_INTERVAL_MS           16u
#define LCD_REFRESH_INTERVAL_MS        50u

#define BUTTON_DEBOUNCE_SAMPLES        3u

// ui & fsm timeouts
#define WELCOME_SCREEN_DURATION_MS     2000u
#define PSC_DISCONNECT_TIMEOUT_MS      250u

// device dimentions & buffers
#define LCD_ROWS                       2u
#define LCD_COLS                       16u

// ps controller packet sizes (3-byte header + N-byte payload)
#define PSC_PACKET_LENGTH_DIGITAL      5u  // 3 + 2 bytes (ID 0x41)
#define PSC_PACKET_LENGTH_ANALOG       9u  // 3 + 6 bytes (ID 0x73)
#define PSC_PACKET_LENGTH_DS2_PRESSURE 21u // 3 + 18 bytes (ID 0x79)
#define PSC_MAX_PACKET_BYTES           PSC_PACKET_LENGTH_DS2_PRESSURE

#endif // APP_CONFIG_H
