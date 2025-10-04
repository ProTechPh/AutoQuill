@echo off
echo AutoQuill Setup
echo ================
echo.

echo This script will help you set up your OpenRouter API key.
echo.
echo 1. Go to https://openrouter.ai/ and create an account
echo 2. Get your API key from the dashboard
echo 3. Enter it below when prompted
echo.

set /p API_KEY="Enter your OpenRouter API key: "

if "%API_KEY%"=="" (
    echo No API key entered. Exiting.
    pause
    exit /b 1
)

echo.
echo Setting API key...
setx OPENROUTER_API_KEY "%API_KEY%"

if %ERRORLEVEL% equ 0 (
    echo.
    echo API key set successfully!
    echo.
    echo You can now run AutoQuill using:
    echo   run.bat
    echo.
    echo Or manually:
    echo   build\bin\Release\AutoQuill.exe
) else (
    echo.
    echo Failed to set API key. Please try again.
)

echo.
pause
