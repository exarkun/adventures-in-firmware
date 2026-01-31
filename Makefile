TARGET_BOARD_NAME ?= STM32F030F4
APP ?= blink

BOARD_DIR = board/$(TARGET_BOARD_NAME)
BUILD_DIR = build

# Board defines: CC, OBJCOPY, SIZE, CFLAGS, LDFLAGS, OBJS, TARGETS
include $(BOARD_DIR)/board.mk

ELF = $(BUILD_DIR)/firmware.elf
HEX = $(BUILD_DIR)/firmware.hex
BIN = $(BUILD_DIR)/firmware.bin

all: $(TARGETS)
	@$(SIZE) $(ELF)

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/%.o: $(BOARD_DIR)/%.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) -Iinclude $< -o $@

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) -Iinclude $< -o $@

$(BUILD_DIR)/%.o: src/apps/$(APP)/%.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) -Iinclude $< -o $@

$(ELF): $(OBJS)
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
