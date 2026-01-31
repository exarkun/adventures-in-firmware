BOARD_CC = avr-gcc
BOARD_OBJCOPY = avr-objcopy
BOARD_SIZE = avr-size

BOARD_CFLAGS = -mmcu=atmega644p -DF_CPU=16000000UL
BOARD_LDFLAGS = -mmcu=atmega644p

BOARD_OBJS = $(BUILD_DIR)/hal.o
