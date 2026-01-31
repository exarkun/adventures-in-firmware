# x86_64 Linux toolchain

BOARD_CC = clang
BOARD_OBJCOPY = objcopy
BOARD_OBJDUMP = objdump
BOARD_SIZE = size

BOARD_CLAGS =

# Disable PIE generation.  The actual point of this is to get a side-effect
# where spaces in filenames no longer breaks clang builds when clang fails to
# properly quote path arguments to ld.
BOARD_LDFLAGS = -no-pie

BOARD_OBJS = $(BUILD_DIR)/hal.o
