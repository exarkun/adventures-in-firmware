# AVR toolchain
CC = avr-gcc
OBJCOPY = avr-objcopy
SIZE = avr-size

CFLAGS = -mmcu=atmega644p -DF_CPU=16000000UL -O2 -g -Wall -Wextra
LDFLAGS = -mmcu=atmega644p

SRCS = $(BOARD_SRC_DIR)/hal.c $(APP_SRC_DIR)/main.c
OBJS = $(BUILD_DIR)/hal.o $(BUILD_DIR)/main.o

TARGETS = $(BUILD_DIR)/firmware.hex
