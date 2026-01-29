# Compiler and tools
CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
OBJDUMP = arm-none-eabi-objdump
SIZE = arm-none-eabi-size

# Target
TARGET_BOARD_NAME ?= STM32F030F4

# Directories
APP_SRC_DIR = src
BOARD_SRC_DIR = board/$(TARGET_BOARD_NAME)
BUILD_DIR = build

# Compiler flags
CFLAGS = -mcpu=cortex-m0 -mthumb -O2 -g -Wall -Wextra

# Linker flags
LDFLAGS = -mcpu=cortex-m0 -mthumb -T $(BOARD_SRC_DIR)/linker.ld -nostartfiles -Wl,-Map=$(BUILD_DIR)/firmware.map

# Source files
SRCS = $(BOARD_SRC_DIR)/startup.c $(APP_SRC_DIR)/main.c

# Object files
OBJS = $(BUILD_DIR)/startup.o $(BUILD_DIR)/main.o

# Target files
ELF = $(BUILD_DIR)/firmware.elf
BIN = $(BUILD_DIR)/firmware.bin
HEX = $(BUILD_DIR)/firmware.hex
DIS = $(BUILD_DIR)/firmware.dis

# Default target
all: $(BIN) $(HEX) $(DIS)
	@echo "Build complete!"
	@$(SIZE) $(ELF)

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compile startup code
$(BUILD_DIR)/startup.o: $(BOARD_SRC_DIR)/startup.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

# Compile main application
$(BUILD_DIR)/main.o: $(APP_SRC_DIR)/main.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

# Link
$(ELF): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $(OBJS)

# Generate binary
$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@

# Generate hex file
$(HEX): $(ELF)
	$(OBJCOPY) -O ihex $< $@

# Generate disassembly
$(DIS): $(ELF)
	$(OBJDUMP) -d $< > $@

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR)

# Phony targets
.PHONY: all clean
