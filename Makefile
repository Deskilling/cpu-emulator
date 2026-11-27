.DEFAULT_GOAL := help
.PHONY: help all release run clean sanitize leaks valgrind

## Show this help
help:
	@ grep -h -A 1 "^## " $(MAKEFILE_LIST) \
	| grep -v "^--$$" \
	| awk -F "## " '/^## / { desc = $$2; next } { sub(/:.*/, "", $$1); printf "\033[36m%-20s\033[0m %s\n", $$1, desc }'

PROJECT   ?= cpu-emulator
BUILD_DIR ?= build
SRC_DIR   ?= src
PKGS      ?=

CC        := clang
MODE      ?= -g -O0
SAN       ?=

PKG_CFLAGS := $(if $(PKGS),$(shell pkg-config --cflags $(PKGS)))
PKG_LIBS   := $(if $(PKGS),$(shell pkg-config --libs $(PKGS)))

CFLAGS    += -std=c99 -Wall -Wextra -I. -Iinclude -MMD -MP $(MODE) $(SAN) $(PKG_CFLAGS)
LDFLAGS   += $(SAN)
LDLIBS    += -lm $(PKG_LIBS)

OBJ_DIR := $(BUILD_DIR)/obj
TARGET  := $(BUILD_DIR)/bin/$(PROJECT)
SRCS    := $(shell find $(SRC_DIR) -name "*.c")
OBJS    := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

## compiles target and updates compile_commands.json
all: $(TARGET) compile_commands.json

## optimized build without debug info
release:
	@$(MAKE) BUILD_DIR=$(BUILD_DIR)/release MODE="-O2 -DNDEBUG" $(BUILD_DIR)/release/bin/$(PROJECT)

## builds and runs the program
run: all
	$(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(OBJS) -o $@ $(LDFLAGS) $(LDLIBS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MJ $@.json -c $< -o $@

compile_commands.json: $(OBJS)
	@(echo '['; cat $(OBJS:.o=.o.json) | sed '$$ s/,$$//'; echo ']') > $@

## removes the build directory and compile_commands.json
clean:
	rm -rf $(BUILD_DIR) compile_commands.json

-include $(OBJS:.o=.d)

## runs with AddressSanitizer + UBSan (mac and linux)
sanitize:
	@$(MAKE) BUILD_DIR=$(BUILD_DIR)/sanitize SAN="-fsanitize=address,undefined -fno-omit-frame-pointer" $(BUILD_DIR)/sanitize/bin/$(PROJECT)
	$(BUILD_DIR)/sanitize/bin/$(PROJECT)

## runs leaks (mac)
leaks: all
	leaks --atExit -- $(TARGET)

## runs valgrind (linux)
valgrind: all
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --error-exitcode=1 $(TARGET)
