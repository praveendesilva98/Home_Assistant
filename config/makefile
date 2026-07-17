# config/makefile
# Run with: make -f config/makefile   (from anywhere, path-independent)

# --- Resolve project root relative to this Makefile's own location ---
ROOT_DIR := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/..)

CXX      := g++
CC       := gcc
CXXFLAGS := -std=c++17 -Wall -Wextra -g
CFLAGS   := -Wall -Wextra -g
BUILD_DIR := $(ROOT_DIR)/build
TARGET   := $(BUILD_DIR)/Home_Assistant

# --- Source directories (C++ project code) ---
SRC_DIRS := $(ROOT_DIR)/code/Claude_Manager \
            $(ROOT_DIR)/code/Info_Manager \
            $(ROOT_DIR)/code/Lighting_Manager \
            $(ROOT_DIR)/code/GUI_Manager

INCLUDES := $(addprefix -I,$(SRC_DIRS)) \
            -I$(ROOT_DIR)/code \
            -I$(ROOT_DIR)/code/lvgl \
            -I$(ROOT_DIR)/code/GUI_Manager

# --- Auto-discover .cpp sources ---
CPP_SOURCES := $(shell find $(SRC_DIRS) -maxdepth 1 -name '*.cpp') $(ROOT_DIR)/code/main.cpp
CPP_SOURCES := $(sort $(CPP_SOURCES))
CPP_OBJECTS := $(patsubst $(ROOT_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(CPP_SOURCES))

# --- LVGL C sources (compiled separately since they're .c, not .cpp) ---
LVGL_SOURCES := $(shell find $(ROOT_DIR)/code/lvgl/src -name '*.c')
LVGL_OBJECTS := $(patsubst $(ROOT_DIR)/%.c,$(BUILD_DIR)/%.o,$(LVGL_SOURCES))

ALL_OBJECTS := $(CPP_OBJECTS) $(LVGL_OBJECTS)

# --- Libraries ---
LIBS := -lcurl -lSDL2 -pthread

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(ALL_OBJECTS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

# Rule for compiling project .cpp files
$(BUILD_DIR)/%.o: $(ROOT_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Rule for compiling LVGL's .c files
$(BUILD_DIR)/%.o: $(ROOT_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

run: all
	$(TARGET)

clean:
	rm -rf $(BUILD_DIR)