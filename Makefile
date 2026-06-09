CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -g -Iinclude
LDFLAGS =

SRC_DIR  = src
OBJ_DIR  = build
BIN_DIR  = bin
TEST_DIR = test

SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

TARGET      = $(BIN_DIR)/riscv-decoder
TEST_TARGET = $(BIN_DIR)/test_decoder

.PHONY: all clean test debug release valgrind help

all: dirs $(TARGET)

dirs:
	@mkdir -p $(OBJ_DIR) $(BIN_DIR)

$(TARGET): $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^
	@echo "Build complete: $@"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

debug: CFLAGS += -DDEBUG -O0
debug: all

release: CFLAGS += -O2 -DNDEBUG
release: all

test: all test_units
	@echo ""
	@echo "=== Running decoder on mixed.hex ==="
	./$(TARGET) $(TEST_DIR)/programs/mixed.hex

test_units: dirs $(OBJ_DIR)/decoder.o $(OBJ_DIR)/memory.o
	$(CC) $(CFLAGS) -o $(TEST_TARGET) \
	    $(TEST_DIR)/test_decoder.c \
	    $(OBJ_DIR)/decoder.o \
	    $(OBJ_DIR)/memory.o
	@echo "=== Unit Tests ==="
	./$(TEST_TARGET)

valgrind: all
	valgrind --leak-check=full --error-exitcode=1 \
	    ./$(TARGET) $(TEST_DIR)/programs/mixed.hex

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

help:
	@echo "Targets: all, debug, release, test, valgrind, clean, help"
