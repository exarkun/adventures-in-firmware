CC = avr-gcc
OBJCOPY = avr-objcopy
SIZE = avr-size

CFLAGS = -mmcu=atmega644p -DF_CPU=16000000UL -O2 -g -Wall
LDFLAGS = -mmcu=atmega644p

OBJS = $(BUILD_DIR)/hal.o $(BUILD_DIR)/main.o $(BUILD_DIR)/app.o

TARGETS = $(HEX)
