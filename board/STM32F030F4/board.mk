# ARM Cortex-M0 toolchain
CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
OBJDUMP = arm-none-eabi-objdump
SIZE = arm-none-eabi-size

# Compiler flags
CFLAGS = -mcpu=cortex-m0 -mthumb -O2 -g -Wall -Wextra

# Linker flags
LDFLAGS = -mcpu=cortex-m0 -mthumb -T $(BOARD_SRC_DIR)/linker.ld -nostartfiles -Wl,-Map=$(BUILD_DIR)/firmware.map

OBJS = $(BUILD_DIR)/hal.o $(BUILD_DIR)/main.o $(BUILD_DIR)/app.o

# Output targets
TARGETS = $(HEX)
