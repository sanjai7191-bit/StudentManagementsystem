# ─────────────────────────────────────────────────────────────
#  Student Management System - Makefile
# ─────────────────────────────────────────────────────────────

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2
INCLUDES := -Iinclude
TARGET   := sms
BUILD    := build

SRCS := src/main.cpp \
        src/Student.cpp \
        src/FileHandler.cpp \
        src/StudentManager.cpp \
        src/Menu.cpp

OBJS := $(patsubst src/%.cpp, $(BUILD)/%.o, $(SRCS))

# ─── Default target ───────────────────────────────────────────

.PHONY: all clean run dirs

all: dirs $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo ""
	@echo "  ✓ Build successful → ./$(TARGET)"

# ─── Compile source files ─────────────────────────────────────

$(BUILD)/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# ─── Create directories ───────────────────────────────────────

dirs:
	@mkdir -p $(BUILD) data

# ─── Run the application ──────────────────────────────────────

run: all
	./$(TARGET)

# ─── Clean build artifacts ────────────────────────────────────

clean:
	rm -rf $(BUILD) $(TARGET)
	@echo "  ✓ Cleaned build artifacts."

# ─── Debug build ──────────────────────────────────────────────

debug: CXXFLAGS += -g -DDEBUG
debug: dirs $(TARGET)
	@echo "  ✓ Debug build ready."
