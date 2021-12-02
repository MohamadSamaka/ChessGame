# make          builds the game
# make run      builds it and starts it
# make clean    deletes everything that was built
# make rebuild  clean and build again

ifneq ($(OS),Windows_NT)
$(error this game uses the windows console, build it on windows)
endif

SHELL := cmd.exe

CXX      := g++
CXXFLAGS := -std=c++14 -Wall -Wextra -O2 -MMD -MP
LDFLAGS  := -static

SRC_DIR   := main/main
BUILD_DIR := build
TARGET    := $(BUILD_DIR)/chess.exe

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))

.PHONY: all run clean rebuild

all: $(TARGET)

# linking
$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) $^ -o $@

# compiling
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR):
	if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)

run: all
	$(subst /,\,$(TARGET))

clean:
	if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)

rebuild:
	"$(MAKE)" clean
	"$(MAKE)" all

# so changing a header rebuilds the files that use it
-include $(OBJS:.o=.d)
