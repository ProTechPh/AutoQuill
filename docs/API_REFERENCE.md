# AutoQuill API Reference

## Overview

AutoQuill is a Windows C++ application that provides AI-powered text transformation through global hotkeys. The application consists of several core components that work together to capture selected text, transform it using the OpenRouter API, and replace it in-place.

## Core Classes

### Clipboard Class

The `Clipboard` class handles all clipboard operations and text conversion between different encodings.

#### Public Methods

```cpp
class Clipboard {
public:
    // Core clipboard operations
    static bool CopySelection();
    static bool PasteSelection();
    static std::wstring GetText();
    static bool SetText(const std::wstring& text);
    
    // Text encoding conversion
    static std::string WideStringToUtf8(const std::wstring& wide);
    static std::wstring Utf8ToWideString(const std::string& utf8);
};
```

#### Method Details

**`static bool CopySelection()`**
- **Purpose**: Simulates Ctrl+C to copy the currently selected text
- **Returns**: `true` if the operation was initiated successfully
- **Implementation**: Uses `SendInput` to send keyboard chord
- **Note**: Includes an 80ms delay to allow copy operation to complete

**`static bool PasteSelection()`**
- **Purpose**: Simulates Ctrl+V to paste text from clipboard
- **Returns**: `true` if the operation was initiated successfully
- **Implementation**: Uses `SendInput` to send keyboard chord

**`static std::wstring GetText()`**
- **Purpose**: Retrieves text from the Windows clipboard
- **Returns**: Wide string containing clipboard text, empty string on failure
- **Error Handling**: Returns empty string if clipboard cannot be opened or locked
- **Thread Safety**: Not thread-safe, should be called from main thread

**`static bool SetText(const std::wstring& text)`**
- **Purpose**: Sets text in the Windows clipboard
- **Parameters**: 
  - `text`: Wide string to place in clipboard
- **Returns**: `true` if successful, `false` on failure
- **Error Handling**: Returns `false` if clipboard operations fail
- **Memory Management**: Uses `GlobalAlloc` for clipboard data

**`static std::string WideStringToUtf8(const std::wstring& wide)`**
- **Purpose**: Converts wide string to UTF-8 encoding
- **Parameters**: 
  - `wide`: Wide string to convert
- **Returns**: UTF-8 encoded string
- **Error Handling**: Returns empty string on conversion failure
- **Use Case**: Required for API communication

**`static std::wstring Utf8ToWideString(const std::string& utf8)`**
- **Purpose**: Converts UTF-8 string to wide string
- **Parameters**: 
  - `utf8`: UTF-8 encoded string to convert
- **Returns**: Wide string
- **Error Handling**: Returns empty string on conversion failure
- **Use Case**: Required for Windows clipboard operations

### HotkeyHandler Class

The `HotkeyHandler` class manages global hotkey registration and text transformation workflow.

#### Public Methods

```cpp
class HotkeyHandler {
public:
    // Hotkey constants
    static constexpr int ID_HK_GRAMMAR = 1;
    static constexpr int ID_HK_REPHRASE = 2;
    static constexpr int ID_HK_POLITE = 3;
    static constexpr int ID_HK_ROMANTIC = 4;
    
    // Core functionality
    static bool RegisterHotkeys(HWND hwnd);
    static void UnregisterHotkeys(HWND hwnd);
    static TransformMode GetModeFromHotkeyId(int id);
    static void HandleHotkey(TransformMode mode);
    
    // UI callbacks
    static void (*OnProcessingStart)();
    static void (*OnProcessingEnd)();
};
```

#### Method Details

**`static bool RegisterHotkeys(HWND hwnd)`**
- **Purpose**: Registers all global hotkeys with Windows
- **Parameters**: 
  - `hwnd`: Window handle to receive hotkey messages
- **Returns**: `true` if all hotkeys registered successfully
- **Hotkeys Registered**:
  - `Ctrl+Alt+G`: Grammar correction
  - `Ctrl+Alt+R`: Rephrase for clarity
  - `Ctrl+Alt+P`: Polite tone
  - `Ctrl+Alt+M`: Romantic tone
- **Error Handling**: Returns `false` if any hotkey registration fails

**`static void UnregisterHotkeys(HWND hwnd)`**
- **Purpose**: Unregisters all hotkeys when application exits
- **Parameters**: 
  - `hwnd`: Window handle that registered the hotkeys
- **Thread Safety**: Should be called from main thread

**`static TransformMode GetModeFromHotkeyId(int id)`**
- **Purpose**: Maps hotkey ID to transformation mode
- **Parameters**: 
  - `id`: Hotkey ID from Windows message
- **Returns**: Corresponding `TransformMode` enum value
- **Default**: Returns `TransformMode::Grammar` for unknown IDs

**`static void HandleHotkey(TransformMode mode)`**
- **Purpose**: Processes hotkey press and initiates text transformation
- **Parameters**: 
  - `mode`: Transformation mode to apply
- **Threading**: Runs transformation in separate thread to avoid UI blocking
- **Workflow**:
  1. Notifies UI of processing start
  2. Copies selected text
  3. Calls OpenRouter API
  4. Replaces text with transformed version
  5. Notifies UI of processing end
- **Error Handling**: Catches exceptions and ensures UI state is reset

### OpenRouterClient Class

The `OpenRouterClient` class handles communication with the OpenRouter API for text transformation.

#### Public Methods

```cpp
class OpenRouterClient {
public:
    static std::string TransformText(const std::string& text, TransformMode mode);
};
```

#### Method Details

**`static std::string TransformText(const std::string& text, TransformMode mode)`**
- **Purpose**: Transforms text using OpenRouter API
- **Parameters**: 
  - `text`: UTF-8 encoded text to transform
  - `mode`: Transformation mode to apply
- **Returns**: Transformed text as UTF-8 string, empty string on failure
- **API Details**:
  - Model: `z-ai/glm-4.5-air:free`
  - Endpoint: `https://openrouter.ai/api/v1/chat/completions`
  - Authentication: Bearer token from `OPENROUTER_API_KEY` environment variable
- **Error Handling**: Returns empty string on any failure

#### Private Methods

**`static std::string GetApiKey()`**
- **Purpose**: Retrieves API key from environment variable
- **Returns**: API key string, empty string if not found
- **Environment Variable**: `OPENROUTER_API_KEY`

**`static std::string GetModePrompt(TransformMode mode)`**
- **Purpose**: Returns appropriate prompt for transformation mode
- **Parameters**: 
  - `mode`: Transformation mode
- **Returns**: System prompt string for the mode

**`static double GetModeTemperature(TransformMode mode)`**
- **Purpose**: Returns temperature setting for transformation mode
- **Parameters**: 
  - `mode`: Transformation mode
- **Returns**: Temperature value (0.0-1.0)
- **Temperature Values**:
  - Grammar: 0.2 (deterministic)
  - Rephrase: 0.5 (balanced)
  - Polite: 0.4 (slightly creative)
  - Romantic: 0.7 (creative)

**`static std::string MakeHttpRequest(const std::string& requestBody)`**
- **Purpose**: Makes HTTP POST request to OpenRouter API
- **Parameters**: 
  - `requestBody`: JSON request body
- **Returns**: JSON response string, empty string on failure
- **Implementation**: Uses WinHTTP for secure HTTPS communication
- **Error Handling**: Returns empty string on any HTTP error

**`static std::string ExtractResponseContent(const std::string& response)`**
- **Purpose**: Extracts transformed text from API response
- **Parameters**: 
  - `response`: JSON response from API
- **Returns**: Cleaned text content, empty string on parsing error
- **Processing**: Removes whitespace and surrounding quotes

## Enums

### TransformMode

```cpp
enum class TransformMode {
    Grammar,    // Fix grammar and spelling
    Rephrase,   // Rephrase for clarity
    Polite,     // Rewrite in polite tone
    Romantic    // Rewrite in romantic tone
};
```

## Error Handling

### Common Error Scenarios

1. **Hotkey Registration Failure**
   - Cause: Another application using the same hotkey combination
   - Handling: Application continues with warning message
   - User Action: Close conflicting application or restart AutoQuill

2. **API Key Missing**
   - Cause: `OPENROUTER_API_KEY` environment variable not set
   - Handling: Transformation silently fails
   - User Action: Set environment variable with valid API key

3. **Network Errors**
   - Cause: Internet connection issues or API unavailability
   - Handling: Transformation silently fails
   - User Action: Check internet connection and API status

4. **Clipboard Access Denied**
   - Cause: Another application has clipboard locked
   - Handling: Operation fails silently
   - User Action: Try again after brief delay

## Thread Safety

- **Clipboard operations**: Not thread-safe, must be called from main thread
- **Hotkey handling**: Thread-safe, uses separate thread for transformations
- **UI updates**: Must be called from main thread
- **API calls**: Thread-safe, can be called from any thread

## Memory Management

- **Clipboard data**: Uses Windows `GlobalAlloc`/`GlobalFree` for clipboard operations
- **String handling**: Uses RAII with `std::string` and `std::wstring`
- **HTTP handles**: Properly closed with `WinHttpCloseHandle`
- **Thread management**: Uses `std::thread` with `detach()` for fire-and-forget operations
