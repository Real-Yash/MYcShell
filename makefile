# Custom C Shell Makefile - Command Implementation

# Compiler and flags
CC = gcc
CFLAGS = -g -Wall

# Source files
SRCS = main.c extrafns.c prompt.c ioredirection_pipe.c peek.c warp.c queue.c seek.c proclore.c

# Output binary
TARGET = shell

# Default target
all: $(TARGET)

# Build the shell
$(TARGET): $(SRCS) headers.h
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

# Clean target
.PHONY: clean
clean:
	rm -f $(TARGET) *.o a.out

# Run the shell
run: $(TARGET)
	./$(TARGET)

