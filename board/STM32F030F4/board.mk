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
