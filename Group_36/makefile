# Group - 36
# Akshaj Prashanth Rao - 2022B5A70289P
# Sania Siddiqui - 2022B5A70395P
# Avni Tongia - 2022B4A71312P
# Nandini Banka - 2022B4A70592P
# Shaswat - 2022B3A70518P

CC = gcc
CFLAGS = -Wall -Wextra -std=gnu99 -g -I./src 
TARGET = stage1exe

ifeq ($(OS),Windows_NT)
    SRCS := $(wildcard src/*.c) $(wildcard src/*/*.c) $(wildcard src/*/*/*.c)
    MKDIR = if not exist $(subst /,\,$(dir $@)) mkdir $(subst /,\,$(dir $@))
    RM = rmdir /s /q
    CLEAN_TARGET = if exist build $(RM) build && if exist $(TARGET).exe del $(TARGET).exe
else
    SRCS = $(shell find ./ -name "*.c")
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
