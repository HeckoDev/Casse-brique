# Makefile for Breakout Game
# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
LIBS = -lSDL2 -lm
DEBUG_FLAGS = -g -DDEBUG

# Project name and files
PROJECT_NAME = breakout
SOURCES = main.c function.c
HEADERS = function.h
OBJECTS = $(SOURCES:.c=.o)

# Directories
BUILD_DIR = build
BIN_DIR = bin

# Targets
TARGET = $(BIN_DIR)/$(PROJECT_NAME)
DEBUG_TARGET = $(BIN_DIR)/$(PROJECT_NAME)_debug

# Colors for pretty output
RED = \033[0;31m
GREEN = \033[0;32m
YELLOW = \033[0;33m
BLUE = \033[0;34m
NC = \033[0m # No Color

# Default target
all: $(TARGET)

# Create directories
$(BIN_DIR):
	@mkdir -p $(BIN_DIR)

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

# Release build
$(TARGET): $(BIN_DIR) $(OBJECTS)
	@echo "$(GREEN)Linking $(PROJECT_NAME)...$(NC)"
	$(CC) $(OBJECTS) -o $@ $(LIBS)
	@echo "$(GREEN)Build successful! Executable: $(TARGET)$(NC)"

# Debug build
debug: CFLAGS += $(DEBUG_FLAGS)
debug: $(DEBUG_TARGET)

$(DEBUG_TARGET): $(BIN_DIR) $(OBJECTS)
	@echo "$(YELLOW)Linking $(PROJECT_NAME) (debug)...$(NC)"
	$(CC) $(OBJECTS) -o $@ $(LIBS)
	@echo "$(YELLOW)Debug build successful! Executable: $(DEBUG_TARGET)$(NC)"

# Object files
%.o: %.c $(HEADERS)
	@echo "$(BLUE)Compiling $<...$(NC)"
	$(CC) $(CFLAGS) -c $< -o $@

# Install (copy to /usr/local/bin)
install: $(TARGET)
	@echo "$(GREEN)Installing $(PROJECT_NAME) to /usr/local/bin...$(NC)"
	sudo cp $(TARGET) /usr/local/bin/$(PROJECT_NAME)
	@echo "$(GREEN)Installation complete!$(NC)"

# Uninstall
uninstall:
	@echo "$(RED)Removing $(PROJECT_NAME) from /usr/local/bin...$(NC)"
	sudo rm -f /usr/local/bin/$(PROJECT_NAME)
	@echo "$(RED)Uninstallation complete!$(NC)"

# Run the game
run: $(TARGET)
	@echo "$(GREEN)Starting $(PROJECT_NAME)...$(NC)"
	./$(TARGET)

# Run debug version
run-debug: $(DEBUG_TARGET)
	@echo "$(YELLOW)Starting $(PROJECT_NAME) (debug)...$(NC)"
	./$(DEBUG_TARGET)

# Clean build files
clean:
	@echo "$(RED)Cleaning build files...$(NC)"
	rm -f *.o
	rm -rf $(BUILD_DIR)
	@echo "$(RED)Clean complete!$(NC)"

# Clean everything including binaries
distclean: clean
	@echo "$(RED)Cleaning all generated files...$(NC)"
	rm -rf $(BIN_DIR)
	@echo "$(RED)Distclean complete!$(NC)"

# Check dependencies
check-deps:
	@echo "$(BLUE)Checking dependencies...$(NC)"
	@which gcc > /dev/null || (echo "$(RED)Error: gcc not found$(NC)" && exit 1)
	@pkg-config --exists sdl2 || (echo "$(RED)Error: SDL2 development libraries not found$(NC)" && exit 1)
	@echo "$(GREEN)All dependencies found!$(NC)"

# Package source code
package:
	@echo "$(BLUE)Creating source package...$(NC)"
	tar -czf $(PROJECT_NAME)-src.tar.gz *.c *.h Makefile README.md
	@echo "$(GREEN)Package created: $(PROJECT_NAME)-src.tar.gz$(NC)"

# Show help
help:
	@echo "$(BLUE)Available targets:$(NC)"
	@echo "  $(GREEN)all$(NC)          - Build the game (default)"
	@echo "  $(GREEN)debug$(NC)        - Build debug version with debugging symbols"
	@echo "  $(GREEN)run$(NC)          - Build and run the game"
	@echo "  $(GREEN)run-debug$(NC)    - Build and run debug version"
	@echo "  $(GREEN)install$(NC)      - Install the game to /usr/local/bin"
	@echo "  $(GREEN)uninstall$(NC)    - Remove the game from /usr/local/bin"
	@echo "  $(GREEN)clean$(NC)        - Remove object files and build directory"
	@echo "  $(GREEN)distclean$(NC)    - Remove all generated files"
	@echo "  $(GREEN)check-deps$(NC)   - Check if required dependencies are installed"
	@echo "  $(GREEN)package$(NC)      - Create a source code package"
	@echo "  $(GREEN)help$(NC)         - Show this help message"

# Phony targets (not files)
.PHONY: all debug run run-debug install uninstall clean distclean check-deps package help

# Print variables (for debugging Makefile)
print-%:
	@echo $* = $($*)