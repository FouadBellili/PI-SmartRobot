# Variables
TARGET = main
SRC_DIR = src
BIN_DIR = bin
DOC_DIR = doc
INCLUDE_DIR = include
LIB_DIR = lib
TESTS_DIR = tests
SRC_TEST_DIR = src/tests

CC = gcc
CFLAGS = -Wall -I$(INCLUDE_DIR)
LDFLAGS = -L$(LIB_DIR) -lm

# Source and object files
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(BIN_DIR)/%.o)
DEPS = $(OBJS:.o=.d)

# Default target to build the executable
all: $(BIN_DIR)/$(TARGET)

# Compile the program
$(BIN_DIR)/$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Compile individual object files with dependency generation
$(BIN_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -MMD -c $< -o $@

# Include dependency files
-include $(DEPS)

# Run the program
run: $(BIN_DIR)/$(TARGET)
	./$(BIN_DIR)/$(TARGET)

# Clean up all generated files
clean:
	rm -rf $(BIN_DIR)/*.o $(BIN_DIR)/$(TARGET) $(DEPS)