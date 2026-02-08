TARGET_BOARD_NAME ?= STM32F030F4
APP ?= blink

PRODUCT = $(TARGET_BOARD_NAME)-$(APP)
PRODUCT_DIR = products/$(PRODUCT)

BOARD_DIR = board/$(TARGET_BOARD_NAME)
BUILD_DIR = build

# Check that product configuration exists
ifeq (,$(wildcard $(PRODUCT_DIR)/main.c))
$(error Product $(PRODUCT) is not configured. Create $(PRODUCT_DIR)/main.c)
endif

# Board defines: BOARD_CC, BOARD_OBJCOPY, BOARD_SIZE, BOARD_CFLAGS, BOARD_LDFLAGS, BOARD_OBJS, BOARD_TARGETS
include $(BOARD_DIR)/board.mk

# The board defines the MCU and the MCU determines the C compiler and related
# bits of the toolchain so take whatever tools the board specified.
CC = $(BOARD_CC)
OBJCOPY = $(BOARD_OBJCOPY)

# Also take the compiler and linker flags and augment them with some generic stuff.
CFLAGS = $(BOARD_CFLAGS) -O2 -Wall -Wextra
LDFLAGS = $(BOARD_LDFLAGS)

ELF = $(BUILD_DIR)/$(PRODUCT).elf
HEX = $(BUILD_DIR)/$(PRODUCT).hex
BIN = $(BUILD_DIR)/$(PRODUCT).bin

# The non-board object files
APP_OBJS = $(BUILD_DIR)/main.o $(BUILD_DIR)/app.o $(BUILD_DIR)/rcwl_1601.o $(BUILD_DIR)/nrf24.o $(BUILD_DIR)/nrf24l01.o

all: $(ELF) $(HEX) $(BIN)
	@$(SIZE) $(ELF)

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/%.o: $(BOARD_DIR)/%.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) -Iinclude $< -o $@

$(BUILD_DIR)/%.o: src/library/%.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) -Iinclude -Isrc/library -I$(NRF24) $< -o $@

$(BUILD_DIR)/%.o: src/apps/$(APP)/%.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) -Iinclude -Isrc/library $< -o $@

$(BUILD_DIR)/main.o: $(PRODUCT_DIR)/main.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) -Iinclude -I$(BOARD_DIR) -Isrc/apps/$(APP) $< -o $@

$(BUILD_DIR)/nrf24l01.o: $(NRF24)/nrf24l01.c
	$(CC) -c $(CFLAGS) $< -o $@

$(ELF): $(BOARD_OBJS) $(APP_OBJS)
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
