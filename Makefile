# Directories
SRC_DIR := ./src
INCLUDE_DIR := ./include
BUILD_DIR := ./build

# Compiler Settings
CC := gcc
CFLAGS := -Wall -Wextra

# Source files, Object files,
SRCS := $(shell find $(SRC_DIR) -name '*.c')
OBJS := $(SRCS:%=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

INCS := $(shell find $(INCLUDE_DIR) -type d)
INC_FLAGS := $(addprefix -I,$(INCS))

CFLAGS += $(INC_FLAGS) -MMD -MP


all: NetMesh

NetMesh: $(OBJS)
	#@mkdir -p $(BUILD_DIR)/bin
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.c.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@


clean:
	@rm -rf $(BUILD_DIR)
	@rm NetMesh

.PHONY: clean

-include $(DEPS)
