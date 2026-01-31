# Target board selection
TARGET_BOARD_NAME ?= STM32F030F4

# Directories
APP_SRC_DIR = src
BOARD_SRC_DIR = board/$(TARGET_BOARD_NAME)
BUILD_DIR = build

# Board-specific configuration
ifeq ($(TARGET_BOARD_NAME),STM32F030F4)
    # ARM Cortex-M0 toolchain
    CC = arm-none-eabi-gcc
    OBJCOPY = arm-none-eabi-objcopy
    OBJDUMP = arm-none-eabi-objdump
    SIZE = arm-none-eabi-size

    CFLAGS = -mcpu=cortex-m0 -mthumb -O2 -g -Wall -Wextra
    LDFLAGS = -mcpu=cortex-m0 -mthumb -T $(BOARD_SRC_DIR)/linker.ld -nostartfiles -Wl,-Map=$(BUILD_DIR)/firmware.map

    SRCS = $(BOARD_SRC_DIR)/startup.c $(APP_SRC_DIR)/main.c
    OBJS = $(BUILD_DIR)/startup.o $(BUILD_DIR)/main.o

    TARGETS = $(BUILD_DIR)/firmware.bin $(BUILD_DIR)/firmware.hex $(BUILD_DIR)/firmware.dis

else ifeq ($(TARGET_BOARD_NAME),ATMEGA644PA)
    # AVR toolchain
    CC = avr-gcc
    OBJCOPY = avr-objcopy
    SIZE = avr-size

    CFLAGS = -mmcu=atmega644p -DF_CPU=16000000UL -O2 -g -Wall -Wextra
    LDFLAGS = -mmcu=atmega644p

    SRCS = $(BOARD_SRC_DIR)/hal.c $(APP_SRC_DIR)/main.c
    OBJS = $(BUILD_DIR)/hal.o $(BUILD_DIR)/main.o

    TARGETS = $(BUILD_DIR)/firmware.hex

else
    $(error Unknown board: $(TARGET_BOARD_NAME))
endif

# Common files
ELF = $(BUILD_DIR)/firmware.elf
BIN = $(BUILD_DIR)/firmware.bin
HEX = $(BUILD_DIR)/firmware.hex
DIS = $(BUILD_DIR)/firmware.dis

# Default target
all: $(TARGETS)
	@echo "Build complete for $(TARGET_BOARD_NAME)!"
	@$(SIZE) $(ELF)

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compile source files
$(BUILD_DIR)/%.o: $(BOARD_SRC_DIR)/%.c
	$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/%.o: $(APP_SRC_DIR)/%.c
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
