CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -I./src 
TARGET = compiler

ifeq ($(OS),Windows_NT)
    SRCS := $(recursive_find_c_files) # See helper below
    MKDIR = if not exist $(subst /,\,$(dir $@)) mkdir $(subst /,\,$(dir $@))
    RM = rmdir /s /q
    CLEAN_TARGET = if exist build $(RM) build && if exist $(TARGET).exe del $(TARGET).exe
else
    SRCS = $(shell find src -name "*.c")
    MKDIR = mkdir -p $(dir $@)
    RM = rm -rf
    CLEAN_TARGET = $(RM) build $(TARGET)
endif

OBJS = $(SRCS:%.c=build/%.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	@echo "Linking $(TARGET)..."
	$(CC) $(CFLAGS) -o $@ $^

build/%.o: %.c
	@$(MKDIR)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@echo "Cleaning up..."
	$(CLEAN_TARGET)

.PHONY: all clean

ifeq ($(OS),Windows_NT)
SRCS = $(wildcard src/*.c) $(wildcard src/*/*.c) $(wildcard src/*/*/*.c)
endif
