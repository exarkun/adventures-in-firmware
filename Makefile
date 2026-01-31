TARGET_BOARD_NAME ?= STM32F030F4
APP ?= blink

BOARD_DIR = board/$(TARGET_BOARD_NAME)
BUILD_DIR = build

# Board defines: BOARD_CC, BOARD_OBJCOPY, BOARD_SIZE, BOARD_CFLAGS, BOARD_LDFLAGS, BOARD_OBJS, BOARD_TARGETS
include $(BOARD_DIR)/board.mk

# The board defines the MCU and the MCU determines the C compiler and related
# bits of the toolchain so take whatever tools the board specified.
CC = $(BOARD_CC)
OBJCOPY = $(BOARD_OBJCOPY)

# Also take the compiler and linker flags and augment them with some generic stuff.
CFLAGS = $(BOARD_CFLAGS) -O2 -Wall -Wextra
LDFLAGS = $(BOARD_LDFLAGS)

ELF = $(BUILD_DIR)/firmware.elf
HEX = $(BUILD_DIR)/firmware.hex
BIN = $(BUILD_DIR)/firmware.bin

# The non-board object files.  It might be handy to let the chosen app define
# the necessary object files at some point.
APP_OBJS = $(BUILD_DIR)/main.o $(BUILD_DIR)/app.o

all: $(ELF) $(HEX) $(BIN)
	@$(SIZE) $(ELF)

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/%.o: $(BOARD_DIR)/%.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) -Iinclude $< -o $@

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) -Iinclude $< -o $@

$(BUILD_DIR)/%.o: src/apps/$(APP)/%.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) -Iinclude $< -o $@

$(ELF): $(BOARD_OBJS) $(APP_OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

$(HEX): $(ELF)
	$(OBJCOPY) -O ihex $< $@

$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@

clean:
	rm -rf $(BUILD_DIR)

flash: $(HEX)
ifeq ($(TARGET_BOARD_NAME),ATMEGA644PA)
	avrdude -c arduino -p atmega644p -P /dev/ttyUSB0 -b 115200 \
	        -U flash:w:$(HEX):i
else ifeq ($(TARGET_BOARD_NAME),STM32F030F4)
	@echo "Flash target for STM32F030F4 not yet implemented"
else
	@echo "No flash method defined for $(TARGET_BOARD_NAME)"
endif

.PHONY: all clean flash
