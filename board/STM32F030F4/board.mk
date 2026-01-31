# ARM Cortex-M0 toolchain
BOARD_CC = arm-none-eabi-gcc
BOARD_OBJCOPY = arm-none-eabi-objcopy
BOARD_OBJDUMP = arm-none-eabi-objdump
BOARD_SIZE = arm-none-eabi-size

# Compiler flags
BOARD_CFLAGS = -mcpu=cortex-m0 -mthumb

# Linker flags
BOARD_LDFLAGS = -mcpu=cortex-m0 -mthumb -T $(BOARD_SRC_DIR)/linker.ld -nostartfiles -Wl,-Map=$(BUILD_DIR)/firmware.map

BOARD_OBJS = $(BUILD_DIR)/hal.o
