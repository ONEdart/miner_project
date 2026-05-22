# Compiler & tools
NASM      := nasm
CC        := gcc
CFLAGS    := -Wall -O2 -Iinclude
LDFLAGS   := -Llibs -lsecp256k1 -lpthread

# Directories
ASM_SRC   := asm
C_SRC     := c
BUILD_DIR := build
BIN_DIR   := bin

all: dirs miner tests

dirs:
	mkdir -p $(BUILD_DIR) $(BIN_DIR)

# Assemble Assembly sources
$(BUILD_DIR)/sha256.o: $(ASM_SRC)/sha256.asm $(ASM_SRC)/common.inc
	$(NASM) -f elf64 $< -o $@

$(BUILD_DIR)/mining_loop.o: $(ASM_SRC)/mining_loop.asm $(ASM_SRC)/common.inc
	$(NASM) -f elf64 $< -o $@

# Compile C sources
C_OBJS := $(addprefix $(BUILD_DIR)/,$(notdir $(C_SRC)/main.c:.c=.o) \
                         $(notdir $(C_SRC)/stratum_client.c:.c=.o) \
                         $(notdir $(C_SRC)/wallet.c:.c=.o) \
                         $(notdir $(C_SRC)/utils.c:.c=.o))
$(BUILD_DIR)/%.o: $(C_SRC)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Link binary
miner: $(BUILD_DIR)/sha256.o $(BUILD_DIR)/mining_loop.o $(C_OBJS)
	$(CC) $^ $(LDFLAGS) -o $(BIN_DIR)/miner

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

# Tests
tests:
	$(MAKE) -C tests
