# AutoQuill - Windows Text Transformer

A native Windows C++ tray application that transforms selected text using AI via OpenRouter API. Simply highlight text and press a hotkey to get grammar correction, rephrasing, or tone adjustments.

## 📚 Documentation

For comprehensive documentation, API references, architecture details, and usage examples, see the [Documentation Index](docs/README.md).

**Quick Links:**
- [API Reference](docs/API_REFERENCE.md) - Complete API documentation
- [Architecture Guide](docs/ARCHITECTURE.md) - System design and implementation details  
- [Usage Examples](docs/USAGE_EXAMPLES.md) - Comprehensive usage guide with examples

## Features

- **Global Hotkeys**: Works from any application
  - `Ctrl+Alt+G` - Grammar correction
  - `Ctrl+Alt+R` - Rephrase for clarity
  - `Ctrl+Alt+P` - Rewrite in polite tone
  - `Ctrl+Alt+M` - Rewrite in romantic tone
  - `Ctrl+Alt+H` - Show hotkey help (or `Ctrl+Win+H`)
- **System Tray Integration**: Runs quietly in the background
- **In-place Replacement**: Transforms selected text directly
- **Unicode Support**: Handles international text properly
- **Loading Indicator**: Shows processing status in tray icon and menu
- **Hotkey Information**: Easy access to hotkey reference via tray menu
- **Startup Notification**: Shows hotkeys when app starts
- **About Dialog**: App information and features overview

## Requirements

- Windows 10/11
- Visual Studio Build Tools or Visual Studio 2019+
- CMake 3.20+
- OpenRouter API key

## Build Instructions

1. **Install Dependencies**:
   ```powershell
   # Install Visual Studio Build Tools (if not already installed)
   # Download from: https://visualstudio.microsoft.com/downloads/#build-tools-for-visual-studio-2022
   
   # Install CMake (if not already installed)
   # Download from: https://cmake.org/download/
   ```

2. **Clone and Build**:
   ```powershell
   cd AutoQuill
   cmake -S . -B build -A x64
   cmake --build build --config Release
   ```

3. **Set API Key**:
   ```powershell
   # Set your OpenRouter API key (replace with your actual key)
   setx OPENROUTER_API_KEY "your_openrouter_api_key_here"
   ```

## Usage

1. **Start the Application**:
   ```powershell
   .\build\Release\AutoQuill.exe
   ```

2. **Use the Hotkeys**:
   - Select any text in any application
   - Press one of the hotkeys:
     - `Ctrl+Alt+G` - Fix grammar and spelling
     - `Ctrl+Alt+R` - Rephrase for clarity
     - `Ctrl+Alt+P` - Make it polite and formal
     - `Ctrl+Alt+M` - Make it romantic
     - `Ctrl+Alt+H` - Show hotkey help (or `Ctrl+Win+H`)
   - The selected text will be replaced with the transformed version

3. **System Tray**:
   - Right-click the tray icon to access the menu
   - **Hotkeys** - View all available hotkeys
   - **About** - App information and features
   - **Exit** - Close the application
   - The tray icon shows "Processing..." when transforming text

## API Configuration

The application uses the OpenRouter API with the `z-ai/glm-4.5-air:free` model. You can get a free API key from [OpenRouter](https://openrouter.ai/).

### Temperature Settings by Mode:
- Grammar: 0.2 (more deterministic)
- Rephrase: 0.5 (balanced)
- Polite: 0.4 (slightly creative)
- Romantic: 0.7 (more creative)

## Troubleshooting

**Hotkeys not working?**
- Make sure no other application is using the same hotkey combinations
- Run the application as administrator if needed
- Check that the application is running (look for tray icon)

**API errors?**
- Verify your `OPENROUTER_API_KEY` environment variable is set correctly
- Check your internet connection
- Ensure you have API credits available

**Text not being replaced?**
- Make sure you have text selected before pressing the hotkey
- Try selecting text in a different application
- Check that the target application supports clipboard operations

## Technical Details

- **Language**: C++17
- **UI Framework**: Native Windows API
- **HTTP Client**: WinHTTP
- **JSON Parsing**: Custom lightweight implementation
- **Threading**: std::thread for non-blocking API calls

## License

This project is provided as-is for educational and personal use.
