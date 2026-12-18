# FoodBridge Platform - Makefile

# Compiler and flags
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2
LDFLAGS = 

# Directories
SRC_DIR = src
BUILD_DIR = build
DATA_DIR = data

# Source files
C_SOURCES = $(SRC_DIR)/main.c \
            $(SRC_DIR)/auth.c \
            $(SRC_DIR)/notifications.c \
            $(SRC_DIR)/priority_queue.c \
            $(SRC_DIR)/hashmap.c \
            $(SRC_DIR)/queue.c \
            $(SRC_DIR)/linkedlist.c

# Object files
C_OBJECTS = $(C_SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# Executable name
EXECUTABLE = foodbridge
EXECUTABLE_WIN = foodbridge.exe

# Python server (prefer python3 on Unix systems)
ifeq ($(OS),Windows_NT)
    PYTHON = python
else
    PYTHON = $(shell which python3 2>/dev/null || which python 2>/dev/null || echo python)
endif
SERVER = server.py

# Default target
.PHONY: all
all: $(EXECUTABLE) $(EXECUTABLE_WIN)

# Build for Unix/Linux/Mac
$(EXECUTABLE): $(C_OBJECTS)
	@echo "Building $(EXECUTABLE)..."
	$(CC) $(CFLAGS) $(C_OBJECTS) -o $(EXECUTABLE) $(LDFLAGS)
	@echo "✓ $(EXECUTABLE) built successfully"

# Build for Windows
$(EXECUTABLE_WIN): $(C_OBJECTS)
	@echo "Building $(EXECUTABLE_WIN)..."
	$(CC) $(CFLAGS) $(C_OBJECTS) -o $(EXECUTABLE_WIN) $(LDFLAGS)
	@echo "✓ $(EXECUTABLE_WIN) built successfully"

# Compile object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Create build directory
$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

# Run the Python server
.PHONY: run
run: check-python
	@echo "Starting Python web server..."
	@echo "Server will run on http://localhost:8080"
	$(PYTHON) $(SERVER)

# Start server (alias for run)
.PHONY: start
start: run

# Run the C backend executable
.PHONY: run-c
run-c: $(EXECUTABLE)
	@echo "Running C backend..."
	./$(EXECUTABLE)

# Run C backend on Windows
.PHONY: run-c-win
run-c-win: $(EXECUTABLE_WIN)
	@echo "Running C backend (Windows)..."
	./$(EXECUTABLE_WIN)

# Clean build artifacts
.PHONY: clean
clean:
	@echo "Cleaning build artifacts..."
	@rm -rf $(BUILD_DIR)
	@rm -f $(EXECUTABLE) $(EXECUTABLE_WIN)
	@echo "✓ Clean complete"

# Clean data files (use with caution!)
.PHONY: clean-data
clean-data:
	@echo "WARNING: This will delete all data files!"
	@read -p "Are you sure? [y/N] " -n 1 -r; \
	echo; \
	if [[ $$REPLY =~ ^[Yy]$$ ]]; then \
		rm -rf $(DATA_DIR)/*.txt; \
		echo "✓ Data files cleaned"; \
	else \
		echo "Cancelled"; \
	fi

# Create data directory
.PHONY: init-data
init-data:
	@echo "Creating data directory..."
	@mkdir -p $(DATA_DIR)
	@echo "✓ Data directory created"

# Check if Python is installed
.PHONY: check-python
check-python:
	@echo "Checking Python installation..."
	@$(PYTHON) --version > /dev/null 2>&1 || \
		(echo "ERROR: Python is not installed or not in PATH" && exit 1)
	@echo "✓ Python found: $$($(PYTHON) --version)"

# Check if GCC is installed
.PHONY: check-gcc
check-gcc:
	@echo "Checking GCC installation..."
	@$(CC) --version > /dev/null 2>&1 || \
		(echo "ERROR: GCC is not installed or not in PATH" && exit 1)
	@echo "✓ GCC found: $$($(CC) --version | head -n 1)"

# Install dependencies (placeholder)
.PHONY: install
install: check-python check-gcc init-data
	@echo "✓ All dependencies checked"

# Build and run (full workflow)
.PHONY: build-run
build-run: all run

# Show help
.PHONY: help
help:
	@echo "FoodBridge Platform - Makefile"
	@echo ""
	@echo "Available targets:"
	@echo "  make              - Build executable (Unix/Linux/Mac)"
	@echo "  make all          - Build both Unix and Windows executables"
	@echo "  make run           - Start Python web server"
	@echo "  make start         - Alias for 'run'"
	@echo "  make run-c          - Run C backend (Unix/Linux/Mac)"
	@echo "  make run-c-win     - Run C backend (Windows)"
	@echo "  make clean         - Remove build artifacts"
	@echo "  make clean-data    - Remove data files (interactive)"
	@echo "  make init-data     - Create data directory"
	@echo "  make check-python  - Check Python installation"
	@echo "  make check-gcc     - Check GCC installation"
	@echo "  make install       - Check dependencies and setup"
	@echo "  make build-run     - Build and run server"
	@echo "  make help          - Show this help message"
	@echo ""
	@echo "Examples:"
	@echo "  make               # Build executable"
	@echo "  make run           # Start web server"
	@echo "  make clean         # Clean build files"

# Debug build
.PHONY: debug
debug: CFLAGS += -g -DDEBUG
debug: clean all
	@echo "✓ Debug build complete"

# Release build
.PHONY: release
release: CFLAGS += -DNDEBUG
release: clean all
	@echo "✓ Release build complete"

