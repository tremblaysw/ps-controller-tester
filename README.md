# PlayStation 1 & 2 Controller Tester (`ps-controller-tester`)

A standalone, portable PlayStation 1 & 2 controller testing tool built in bare-metal C11 on an **ATmega328P** (no Arduino runtime).

## Motivation

This project started after picking up a DualShock 2 at a thrift store for a great price — only to get it home and discover none of the face buttons worked. On several DualShock 2 hardware revisions, the pressure-sensitive conductive membrane and foam contact pad degrade over time, leaving the controller looking pristine on the outside while face buttons or triggers fail completely.

This pocketable tester lets you plug in a controller on the spot and verify digital inputs, analog sticks, 12-channel DualShock 2 button pressure, and dual rumble motors within seconds.

## Features

- **Automatic Controller Discovery & Hot-Plug Support:** Probes, configures, and identifies **PS1 Digital** (`0x41`), **DualShock 1** (`0x73`), **DualShock 2** (`0x79`), and **Guitar Hero** controllers over SPI (Mode 3, LSB-first), automatically resetting on disconnect timeout (`250 ms`).
- **Multi-Screen 16x2 LCD Diagnostics:**
  - **Info Screen:** Displays detected controller model and navigation prompts.
  - **Buttons Screen:** Displays live 16-bit active-high button mask, alongside custom CGRAM PlayStation glyphs (`△` and `□`) and button labels.
  - **Sticks / Whammy Screen:** Displays `LX`/`LY` and `RX`/`RY` hex axes (`0x00`–`0xFF`) for DualShock controllers, or the whammy axis for Guitar Hero controllers.
  - **Analog Pressure Screen (DualShock 2):** Three sub-pages (`SELECT` to cycle) showing all 12 pressure-sensitive channels (`U/D/L/R`, `△/O/X/□`, `L1/R1/L2/R2`).
  - **Rumble Test Screen (DualShock 1 & 2):** Cycles between `OFF`, `SMALL`, `LARGE`, and `BOTH` motors (`SELECT` to toggle).
- **Dirty-Row LCD Caching:** Shadow-buffers both 16-character rows and only updates changed lines on the HD44780 bus, eliminating flicker and minimizing SPI traffic.
- **Host-Side Unit & Integration Test Suite:** Built with [Unity](https://github.com/ThrowTheSwitch/Unity) and link-time hardware mocks (`gcc` on Linux/macOS), achieving zero-hardware CI verification of HAL interactions, drivers, FSM transitions, view rendering, and task scheduling.

## Software Architecture

The codebase is organized into four strict downward-dependent layers so all driver and application logic compiles natively on both `avr-gcc` and host `gcc`:

```text
┌──────────────────────────────────────────────────────────┐
│                        src/main.c                        │
│           (MCU HAL Bring-Up & Main Superloop)            │
├──────────────────────────────────────────────────────────┤
│                         src/app/                         │
│   app (Scheduler) --> ui_fsm (State) --> ui_view (LCD)   │
├──────────────────────────────────────────────────────────┤
│                       src/drivers/                       │
│   drv_psc   │   drv_button   │   drv_lcd   │   drv_sr    │
├──────────────────────────────────────────────────────────┤
│                         src/hal/                         │
│  hal_gpio   │   hal_spi   │   hal_timer   │   hal_uart   │
└──────────────────────────────────────────────────────────┘
```

### Cooperative Task Intervals (`src/config/app_config.h`)

| Task | Interval | Responsibility |
| :--- | :--- | :--- |
| **Tick Timer** | Every loop | Rollover-safe `uint32_t` delta tick (`hal_timer_get_ms()`) for welcome screen timeout (`2000 ms`) |
| **Button Poll** | `10 ms` | 3-sample debounce (`30 ms` stable) on `UP`, `SELECT`, and `DOWN` navigation buttons |
| **Controller Poll** | `16 ms` (~60 Hz) | Syncs rumble motor state and runs discovery/poll SPI packet exchange |
| **LCD Refresh** | `50 ms` (20 Hz) | Formats active screen and flushes only modified rows to the 74HC595 + HD44780 |

## Hardware & Pinout (`src/config/board_config.h`)

The ATmega328P runs at **8 MHz** (internal RC oscillator, no external crystal required) on a **5 V** logic rail alongside the **74HC595** shift register and **16x2 HD44780 LCD**, while interfacing with the **3.3 V** PlayStation controller via resistive level shifting (`1 kΩ` / `2 kΩ` voltage dividers on outputs; `3.3 V` pull-ups on open-drain `DATA` and `ACK` inputs).

- **Isolated Rumble Motor Rail (`9 V`):** PlayStation controller Pin 3 (`7.5 V–9 V` motor supply) is fed directly from the `9 V` battery input with bulk decoupling (`100 µF`) so high-current DualShock motor spikes do not sag the regulated `5 V` or `3.3 V` logic rails.

- **In-Circuit Serial Programming (6-Pin AVR ISP):** Exposes `MOSI` (`PB3`), `MISO` (`PB4`), `SCK` (`PB5`), `RESET` (`PC6`), `+5 V`, and `GND` on a standard 2x3 `2.54 mm` header for fuse programming and firmware updates without removing the MCU.



| ATmega328P Pin | Port / Bit | Subsystem | Signal | Notes |
| :--- | :--- | :--- | :--- | :--- |
| Pin 14 | `PB0` | 74HC595 Shift Register | `RCLK` (Latch) | Latches 8-bit LCD data bus (`SPI Mode 0`, MSB-first) |
| Pin 15 | `PB1` | PS1/PS2 Controller | `ACK` | Input with external `3.3 V` pull-up (`1 kΩ`–`4.7 kΩ`) |
| Pin 16 | `PB2` (`SS`) | PS1/PS2 Controller | `ATT` (Chip Select) | Active-low via `1 kΩ` / `2 kΩ` voltage divider (`5 V → 3.33 V`) |
| Pin 17 | `PB3` (`MOSI`) | Shared SPI Bus | `MOSI` / `CMD` / `ISP` | Direct to 74HC595 `SER` & ISP; `1 kΩ` / `2 kΩ` divider to PS `CMD` |
| Pin 18 | `PB4` (`MISO`) | Shared SPI Bus | `MISO` / `DATA` / `ISP` | Direct to ISP; external `3.3 V` pull-up (`1 kΩ`–`4.7 kΩ`) to PS `DATA` |
| Pin 19 | `PB5` (`SCK`) | Shared SPI Bus | `SCK` / `CLK` / `ISP` | Direct to 74HC595 `SRCLK` & ISP; `1 kΩ` / `2 kΩ` divider to PS `CLK` |
| Pin 4 | `PD2` | UI Navigation | `BTN_UP` | Active-low input with internal pull-up |
| Pin 5 | `PD3` | UI Navigation | `BTN_SEL` | Active-low input with internal pull-up |
| Pin 6 | `PD4` | UI Navigation | `BTN_DN` | Active-low input with internal pull-up |
| Pin 12 | `PD6` | 16x2 HD44780 LCD | `RS` | Register Select (`0` = Command, `1` = Data) |
| Pin 13 | `PD7` | 16x2 HD44780 LCD | `EN` | Enable strobe (`R/W` tied permanently to `GND`) |

## Building, Testing & Flashing

### Prerequisites

- **Target Toolchain:** `avr-gcc`, `avr-libc`, `binutils-avr`, `avrdude`
- **Host Test Toolchain:** `gcc`, `make`

### Host Unit & Integration Tests

```bash
make test
```

Runs all 7 Unity test runners (`test_drv_sr_74hc595`, `test_drv_lcd_hd44780`, `test_drv_button`, `test_drv_psc`, `test_ui_fsm`, `test_ui_view`, and `test_app`).

### AVR Firmware Build

```bash
make all
```

Compiles `build/target/ps_controller_tester.hex` (`-Os`, `-std=c11`) and prints `avr-size` memory usage (~5.5 KB Flash / ~1.0 KB SRAM).

### Fuse Configuration & ISP Flashing (8 MHz Internal Oscillator)

Ensure `F_CPU := 8000000UL`, `PROGRAMMER := stk500v1` (for Arduino-as-ISP), and `BAUD := 19200` are set in `Makefile`, then program fuses and flash:

```bash
make fuses
make flash
```

| Fuse | Value | Configuration |
| :--- | :--- | :--- |
| `LFUSE` | `0xE2` | Internal 8 MHz RC oscillator, `CKDIV8` disabled, 65 ms startup |
| `HFUSE` | `0xD9` | `SPIEN` enabled, `BOOTRST` disabled (direct boot at `0x0000`) |
| `EFUSE` | `0xFD` | Brown-Out Detection (BOD) enabled at `2.7 V` |

---

## Repository Structure

```text
├── lib/unity/          # Unity C unit testing framework
├── src/
│   ├── app/            # Cooperative scheduler (app), state machine (ui_fsm), LCD view (ui_view)
│   ├── config/         # Hardware pin mappings (board_config.h), intervals (app_config.h), portability (port.h)
│   ├── drivers/        # Button debounce, 74HC595 shift register, HD44780 LCD, PlayStation SPI protocol
│   ├── hal/            # ATmega328P GPIO, SPI bus reconfiguration, and Timer0 millisecond/microsecond HAL
│   └── main.c          # Target entry point
├── test/
│   ├── mocks/          # Link-time mocks for HAL and driver modules
│   └── test_*.c        # Host unit and integration test suites
└── Makefile            # Dual-target build system (avr-gcc firmware + host gcc test runners)
```

---

## Roadmap

- [ ] **Hardware Bring-Up Verification (`v1.0.0`):** Validate full breadboard prototype with PlayStation 1, DualShock 1, DualShock 2, and Guitar Hero controllers.
- [ ] **C23 Toolchain Migration (`v1.1.0`):** Upgrade compiler target from `-std=c11` to `-std=c23` (`constexpr`, `nullptr`, `[[nodiscard]]`).
- [ ] **Compile-Time UART Debug Logging:** Instrument controller discovery and packet exchanges behind a `DEBUG=1` build flag using `hal_uart`.
- [ ] **Hardware Schematic & Custom PCB:** Capture the multi-rail (`9 V` motor / `5 V` logic / `3.3 V` controller) schematic and 2-layer board layout in KiCad for fabrication.
- [ ] **3D-Printed Enclosure & Project Page:** Design a compact handheld housing with direct-mount LCD cutouts and publish action photos on GitHub Pages.
- [ ] **Controller-Driven UI Navigation:** Optional multi-button shortcut on the connected controller to cycle screens hands-free.
