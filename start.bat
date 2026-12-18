@echo off
echo ========================================
echo    FoodBridge Platform - Starting
echo ========================================
echo.

REM Check if Python is installed
python --version >nul 2>&1
if errorlevel 1 (
    echo ERROR: Python is not installed or not in PATH
    echo Please install Python 3.x and try again
    pause
    exit /b 1
)

REM Check if server.py exists
if not exist server.py (
    echo ERROR: server.py not found
    echo Please make sure you are in the project directory
    pause
    exit /b 1
)

REM Compile C backend (optional)
echo [1/2] Compiling C backend...
gcc -o foodbridge.exe src/main.c src/auth.c src/notifications.c src/priority_queue.c src/hashmap.c src/queue.c src/linkedlist.c -std=c11 2>nul
if errorlevel 1 (
    echo Warning: C compilation failed. Continuing with Python server only...
) else (
    echo ✓ C backend compiled successfully
)
echo.

REM Start Python server
echo [2/2] Starting Python web server...
echo.
echo ========================================
echo    Server starting on http://localhost:8080
echo ========================================
echo.
echo Available URLs:
echo   - Home: http://localhost:8080/
echo   - Restaurant Dashboard: http://localhost:8080/restaurant-dashboard
echo   - NGO Dashboard: http://localhost:8080/ngo-dashboard
echo.
echo Press Ctrl+C to stop the server
echo ========================================
echo.

python server.py

pause

