# Compiler & Prefix detection (supports both Intel /usr/local and Apple Silicon /opt/homebrew)
CXX := clang++
PREFIX := $(shell if [ -f /opt/homebrew/include/raylib.h ]; then echo /opt/homebrew; else echo /usr/local; fi)

# Flags
BASE_CXXFLAGS := -std=c++17 -Wall -Wextra -MMD -MP -Isrc -I$(PREFIX)/include
BUILD_FLAGS   ?= -g -O0
CXXFLAGS       = $(BASE_CXXFLAGS) $(BUILD_FLAGS)
LDFLAGS       := -L$(PREFIX)/lib -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo -framework CoreAudio -framework AudioToolbox -framework QuartzCore

# Directories & Files
TARGET := build/tetris
SRCS   := $(shell find src -name '*.cpp')
OBJS   := $(patsubst src/%.cpp,build/obj/%.o,$(SRCS))
DEPS   := $(OBJS:.o=.d)

.PHONY: all build debug release run clean

all: debug

build: debug

debug: BUILD_FLAGS := -g -O0
debug: $(TARGET)

release: BUILD_FLAGS := -O2
release: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

build/obj/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPS)

run: build
	./$(TARGET)

clean:
	rm -rf build
