# ========
# Project & HW Config
# ========

PROJECT			:= ps_controller_tester
MCU				:= atmega328p
F_CPU			:= 16000000UL#8000000UL

# temporarily running it at 16MHz and 115200 baud until I'm ready
#	 to change the fuses and pull the mcu from my arduino

# Using arduino uno as ISP
AVRDUDE_MCU		:= m328p
PROGRAMMER 		:= arduino
PORT			:= /dev/ttyACM0
BAUD			:= 115200#19200

# Fuses: 8MHz internal oscillator, full speed. No bootloader. 2.7v BOD
LFUSE			:= 0xE2
HFUSE			:= 0xD9
EFUSE			:= 0xFD

# ========
# Directories & Source
# ========

BUILD_DIR		:= build
TARGET_DIR		:= $(BUILD_DIR)/target
HOST_DIR		:= $(BUILD_DIR)/host

INC_DIRS		:= -Isrc/app -Isrc/drivers -Isrc/hal -Isrc/config

SHARED_SRCS		:= $(wildcard src/app/*.c) $(wildcard src/drivers/*.c)

TARGET_SRCS		:= src/main.c $(wildcard src/hal/*.c) $(SHARED_SRCS)
TARGET_OBJS		:= $(patsubst %.c, $(TARGET_DIR)/%.o, $(TARGET_SRCS))
TARGET_DEPS		:= $(TARGET_OBJS:.o=.d)

TEST_SRCS		:= $(wildcard test/test_*.c)
TEST_BINS		:= $(patsubst test/%.c, $(HOST_DIR)/%, $(TEST_SRCS))

HOST_SRCS		:= $(TEST_SRCS) $(wildcard test/mocks/*.c) $(SHARED_SRCS) lib/unity/unity.c
HOST_OBJS		:= $(patsubst %.c, $(HOST_DIR)/%.o, $(HOST_SRCS))
HOST_DEPS		:= $(HOST_OBJS:.o=.d)

UNITY_OBJ		:= $(HOST_DIR)/lib/unity/unity.o
HAL_MOCK_OBJS 	:= $(HOST_DIR)/test/mocks/mock_hal_gpio.o \
				   $(HOST_DIR)/test/mocks/mock_hal_spi.o \
				   $(HOST_DIR)/test/mocks/mock_hal_timer.o


# ========
# Toolchain & compiler flags
# ========

CC_AVR			:= avr-gcc
OBJCOPY			:= avr-objcopy
SIZE			:= avr-size
AVRDUDE			:= avrdude

CFLAGS_AVR		:= -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -std=c11 -Wall -Wextra -Wpedantic \
				-ffunction-sections -fdata-sections -MMD -MP $(INC_DIRS)
LDFLAGS_AVR		:= -mmcu=$(MCU) -Wl,--gc-sections

CC_HOST			:= gcc
CFLAGS_HOST		:= -std=c11 -g -O0 -DUNIT_TEST -Wall -Wextra -Wpedantic \
				-MMD -MP $(INC_DIRS) -Itest/mocks -Ilib/unity

# ========
# Build targets
# ========

.PHONY: all firmware test flash fuses clean

all: firmware

# AVR Firmware
firmware: $(TARGET_DIR)/$(PROJECT).hex

$(TARGET_DIR)/$(PROJECT).hex: $(TARGET_DIR)/$(PROJECT).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@
	@echo "--- Memory Usage ---"
	$(SIZE) --format=avr --mcu=$(MCU) $<

$(TARGET_DIR)/$(PROJECT).elf: $(TARGET_OBJS)
	@mkdir -p $(dir $@)
	$(CC_AVR) $(LDFLAGS_AVR) $^ -o $@

$(TARGET_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC_AVR) $(CFLAGS_AVR) -c $< -o $@


# Host-side testing
.SECONDARY: $(HOST_OBJS)
test: $(TEST_BINS)
	@echo "--- Running Host Unit Tests ---"
	@for runner in $(TEST_BINS); do \
		./$$runner || exit 1; \
	done

$(HOST_DIR)/test_%: $(HOST_DIR)/test/test_%.o $(UNITY_OBJ)
	@mkdir -p $(dir $@)
	$(CC_HOST) $^ -o $@

$(HOST_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC_HOST) $(CFLAGS_HOST) -c $< -o $@


# Explicit per-test dependencies
$(HOST_DIR)/test_sr_74hc595_driver: \
	$(HOST_DIR)/src/drivers/sr_74hc595_driver.o \
	$(HAL_MOCK_OBJS)

$(HOST_DIR)/test_lcd_hd44780_driver: \
	$(HOST_DIR)/src/drivers/lcd_hd44780_driver.o \
	$(HOST_DIR)/src/drivers/sr_74hc595_driver.o \
	$(HAL_MOCK_OBJS)

$(HOST_DIR)/test_btn_driver: \
	$(HOST_DIR)/src/drivers/btn_driver.o \
	$(HAL_MOCK_OBJS)

$(HOST_DIR)/test_psc_driver: \
	$(HOST_DIR)/src/drivers/psc_driver.o \
	$(HAL_MOCK_OBJS)

$(HOST_DIR)/test_ui_fsm: \
	$(HOST_DIR)/src/app/ui_fsm.o

$(HOST_DIR)/test_ui_view: \
	$(HOST_DIR)/src/app/ui_view.o \
	$(HOST_DIR)/test/mocks/mock_lcd_hd44780_driver.o

$(HOST_DIR)/test_app: \
	$(HOST_DIR)/src/app/app.o \
	$(HOST_DIR)/src/app/ui_fsm.o \
	$(HOST_DIR)/src/app/ui_view.o \
	$(HOST_DIR)/test/mocks/mock_hal_timer.o \
	$(HOST_DIR)/test/mocks/mock_btn_driver.o \
	$(HOST_DIR)/test/mocks/mock_psc_driver.o \
	$(HOST_DIR)/test/mocks/mock_lcd_hd44780_driver.o


# Flashing HW & fuse programming
flash: $(TARGET_DIR)/$(PROJECT).hex
	$(AVRDUDE) -c $(PROGRAMMER) -p $(AVRDUDE_MCU) -P $(PORT) -b $(BAUD) \
	-U flash:w:$<:i

fuses:
	$(AVRDUDE) -c $(PROGRAMMER) -p $(AVRDUDE_MCU) -P $(PORT) -b $(BAUD) \
	-U lfuse:w:$(LFUSE):m -U hfuse:w:$(HFUSE):m -U efuse:w:$(EFUSE):m


clean:
	rm -rf $(BUILD_DIR)

# include auto-generated header dependency files
-include $(TARGET_DEPS) $(HOST_DEPS)
