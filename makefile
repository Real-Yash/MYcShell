# Custom C Shell Makefile - Organized Directory Structure

# Compiler and flags
CC = gcc
CFLAGS = -g -Wall -Iinclude

# Directories
SRC_DIR = src
INCLUDE_DIR = include
BIN_DIR = bin

# Source files (wildcards)
SRCS = $(wildcard $(SRC_DIR)/*.c)
HEADERS = $(wildcard $(INCLUDE_DIR)/*.h)

# Output binary
TARGET = $(BIN_DIR)/shell

# Default target
all: $(BIN_DIR) $(TARGET)

# Create bin directory if it doesn't exist
$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# Build the shell
$(TARGET): $(SRCS) $(HEADERS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

# Clean target
.PHONY: clean
clean:
	rm -f $(TARGET) $(BIN_DIR)/* $(SRC_DIR)/*.o

# Run the shell
run: $(TARGET)
	$(TARGET)