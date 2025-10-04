@echo off
echo Building AutoQuill...

REM Create build directory
if not exist build mkdir build

REM Configure with CMake
cmake -S . -B build -A x64
if %ERRORLEVEL% neq 0 (
    echo CMake configuration failed!
    pause
    exit /b 1
)

REM Build the project
cmake --build build --config Release
if %ERRORLEVEL% neq 0 (
    echo Build failed!
    pause
    exit /b 1
)

echo Build successful!
echo Executable: build\Release\AutoQuill.exe
echo.
echo To run:
echo 1. Set your API key: setx OPENROUTER_API_KEY "your_key_here"
echo 2. Run: build\Release\AutoQuill.exe
echo.
pause
