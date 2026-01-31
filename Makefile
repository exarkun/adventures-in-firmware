# Target board selection
TARGET_BOARD_NAME ?= STM32F030F4

# Directories
APP_SRC_DIR = src
BOARD_SRC_DIR = board/$(TARGET_BOARD_NAME)
BUILD_DIR = build

# Get the board-specific toolchain
# Must set:
#   CC
#   OBJCOPY
#   SIZE
#   CFLAGS
#   LDFLAGS
#   SRCS
#   OBJS
#   TARGETS
include $(BOARD_SRC_DIR)/board.mk

# Common files
ELF = $(BUILD_DIR)/firmware.elf
BIN = $(BUILD_DIR)/firmware.bin
HEX = $(BUILD_DIR)/firmware.hex
DIS = $(BUILD_DIR)/firmware.dis

CFLAGS += -Iinclude

# Default target
all: $(TARGETS)
	@echo "Build complete for $(TARGET_BOARD_NAME)!"
	@$(SIZE) $(ELF)

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compile source files
$(BUILD_DIR)/%.o: $(BOARD_SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/%.o: $(APP_SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

# Link
$(ELF): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $(OBJS)

# Generate binary (ARM only)
$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@

# Generate hex file
$(HEX): $(ELF)
	$(OBJCOPY) -O ihex $< $@

# Generate disassembly (ARM only)
$(DIS): $(ELF)
	$(OBJDUMP) -d $< > $@

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR)

# Flash target
flash: $(HEX)
ifeq ($(TARGET_BOARD_NAME),ATMEGA644PA)
	avrdude -c arduino -p atmega644p -P /dev/ttyUSB0 -b 115200 \
	        -U flash:w:$(HEX):i
else ifeq ($(TARGET_BOARD_NAME),STM32F030F4)
	@echo "Flash target for STM32F030F4 not yet implemented"
	@echo "Use J-Link to flash ARM boards"
else
	@echo "No flash method defined for $(TARGET_BOARD_NAME)"
endif

# Phony targets
.PHONY: all clean flash
