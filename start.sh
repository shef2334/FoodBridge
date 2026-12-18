#!/bin/bash

echo "========================================"
echo "   FoodBridge Platform - Starting"
echo "========================================"
echo ""

# Check if Python is installed
if ! command -v python3 &> /dev/null && ! command -v python &> /dev/null; then
    echo "ERROR: Python is not installed or not in PATH"
    echo "Please install Python 3.x and try again"
    exit 1
fi

# Determine Python command
if command -v python3 &> /dev/null; then
    PYTHON_CMD="python3"
else
    PYTHON_CMD="python"
fi

# Check if server.py exists
if [ ! -f "server.py" ]; then
    echo "ERROR: server.py not found"
    echo "Please make sure you are in the project directory"
    exit 1
fi

# Compile C backend (optional)
echo "[1/2] Compiling C backend..."
if command -v gcc &> /dev/null; then
    gcc -o foodbridge src/main.c src/auth.c src/notifications.c src/priority_queue.c src/hashmap.c src/queue.c src/linkedlist.c -std=c11 2>/dev/null
    if [ $? -eq 0 ]; then
        echo "✓ C backend compiled successfully"
    else
        echo "Warning: C compilation failed. Continuing with Python server only..."
    fi
else
    echo "Warning: GCC not found. Skipping C backend compilation..."
fi
echo ""

# Start Python server
echo "[2/2] Starting Python web server..."
echo ""
echo "========================================"
echo "   Server starting on http://localhost:8080"
echo "========================================"
echo ""
echo "Available URLs:"
echo "  - Home: http://localhost:8080/"
echo "  - Restaurant Dashboard: http://localhost:8080/restaurant-dashboard"
echo "  - NGO Dashboard: http://localhost:8080/ngo-dashboard"
echo ""
echo "Press Ctrl+C to stop the server"
echo "========================================"
echo ""

$PYTHON_CMD server.py

