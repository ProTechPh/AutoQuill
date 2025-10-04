@echo off
echo AutoQuill - Text Transformer
echo ============================
echo.

REM Check if API key is set
if "%OPENROUTER_API_KEY%"=="" (
    echo ERROR: OPENROUTER_API_KEY environment variable is not set!
    echo.
    echo Please set your API key first:
    echo setx OPENROUTER_API_KEY "your_openrouter_api_key_here"
    echo.
    echo Then restart this command prompt and run this script again.
    echo.
    pause
    exit /b 1
)

echo API key found. Starting AutoQuill...
echo.
echo NEW FEATURES:
echo   [Loading indicator during processing]
echo   [Hotkey info in tray menu]
echo   [About dialog with app details]
echo   [Startup notification with hotkeys]
echo.
echo Hotkeys:
echo   Ctrl+Alt+G - Grammar correction
echo   Ctrl+Alt+R - Rephrase for clarity  
echo   Ctrl+Alt+P - Polite tone
echo   Ctrl+Alt+M - Romantic tone
echo   Ctrl+Alt+H - Show hotkey help (or Ctrl+Win+H)
echo.
echo Right-click the tray icon for menu options.
echo.

REM Run the application
build\bin\Release\AutoQuill.exe

echo.
echo AutoQuill has exited.
pause
