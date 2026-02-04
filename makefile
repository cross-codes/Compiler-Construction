CC = gcc

CFLAGS = -Wall -Wextra -std=c99 -g -I./src 
TARGET = compiler

SRCS = $(shell find src -name "*.c")
OBJS = $(SRCS:%.c=build/%.o)
all: $(TARGET)

$(TARGET): $(OBJS)
	@echo "Linking $(TARGET)..."
	$(CC) $(CFLAGS) -o $@ $^

build/%.o: %.c
	@mkdir -p $(dir $@)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@echo "Cleaning up..."
	rm -rf build $(TARGET)

.PHONY: all clean
