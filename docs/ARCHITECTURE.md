# AutoQuill Architecture Documentation

## System Overview

AutoQuill is a Windows system tray application that provides AI-powered text transformation through global hotkeys. The application follows a modular architecture with clear separation of concerns between UI management, hotkey handling, clipboard operations, and API communication.

## Architecture Diagram

```
┌─────────────────────────────────────────────────────────────┐
│                    Windows System Tray                      │
│  ┌─────────────────┐  ┌─────────────────┐  ┌─────────────┐  │
│  │   Tray Icon     │  │   Context Menu  │  │ Balloon Tips│  │
│  │   (Processing   │  │   (Hotkeys,     │  │ (Startup    │  │
│  │    Indicator)   │  │    About, Exit) │  │  Notifications)│
│  └─────────────────┘  └─────────────────┘  └─────────────┘  │
└─────────────────────────────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────┐
│                    Main Application                         │
│  ┌─────────────────┐  ┌─────────────────┐  ┌─────────────┐  │
│  │   Window Proc   │  │   Message Loop  │  │   Cleanup   │  │
│  │   (Event        │  │   (WM_HOTKEY,   │  │   (Hotkey   │  │
│  │    Handling)    │  │    WM_TRAYICON) │  │   Unregister)│
│  └─────────────────┘  └─────────────────┘  └─────────────┘  │
└─────────────────────────────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────┐
│                  HotkeyHandler Module                       │
│  ┌─────────────────┐  ┌─────────────────┐  ┌─────────────┐  │
│  │   Hotkey        │  │   Mode          │  │   Thread    │  │
│  │   Registration  │  │   Mapping       │  │   Management│  │
│  │   (Ctrl+Alt+*)  │  │   (Grammar,     │  │   (Async    │  │
│  │                 │  │    Rephrase,    │  │    Processing)│
│  │                 │  │    Polite,      │  │             │  │
│  │                 │  │    Romantic)    │  │             │  │
│  └─────────────────┘  └─────────────────┘  └─────────────┘  │
└─────────────────────────────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────┐
│                   Clipboard Module                          │
│  ┌─────────────────┐  ┌─────────────────┐  ┌─────────────┐  │
│  │   Text          │  │   Encoding      │  │   Keyboard  │  │
│  │   Operations    │  │   Conversion    │  │   Simulation│  │
│  │   (Copy/Paste)  │  │   (UTF-8 ↔     │  │   (SendInput)│
│  │                 │  │    Wide String) │  │             │  │
│  └─────────────────┘  └─────────────────┘  └─────────────┘  │
└─────────────────────────────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────┐
│                OpenRouterClient Module                      │
│  ┌─────────────────┐  ┌─────────────────┐  ┌─────────────┐  │
│  │   API           │  │   HTTP          │  │   Response  │  │
│  │   Configuration │  │   Communication │  │   Processing│  │
│  │   (Model, Temp, │  │   (WinHTTP,     │  │   (JSON     │  │
│  │    Prompts)     │  │    HTTPS)       │  │    Parsing) │  │
│  └─────────────────┘  └─────────────────┘  └─────────────┘  │
└─────────────────────────────────────────────────────────────┘
                                │
                                ▼
┌─────────────────────────────────────────────────────────────┐
│                    OpenRouter API                           │
│  ┌─────────────────┐  ┌─────────────────┐  ┌─────────────┐  │
│  │   Authentication│  │   AI Model      │  │   Response  │  │
│  │   (Bearer Token)│  │   (GLM-4.5-Air) │  │   (JSON)    │  │
│  └─────────────────┘  └─────────────────┘  └─────────────┘  │
└─────────────────────────────────────────────────────────────┘
```

## Component Details

### 1. Main Application (`main.cpp`)

**Responsibilities:**
- Windows application entry point
- Window class registration and creation
- System tray icon management
- Message loop and event dispatching
- Application lifecycle management

**Key Design Decisions:**
- **Hidden Window**: Uses a hidden window to receive system messages
- **System Tray Integration**: Provides non-intrusive background operation
- **Callback Pattern**: Uses function pointers for UI state updates
- **Unicode Support**: Full Unicode support for international text

**Dependencies:**
- Windows API (user32, shell32, gdi32, ole32)
- HotkeyHandler module
- System tray functionality

### 2. HotkeyHandler Module (`HotkeyHandler.hpp/cpp`)

**Responsibilities:**
- Global hotkey registration and management
- Hotkey-to-mode mapping
- Asynchronous text transformation workflow
- UI state callback management

**Key Design Decisions:**
- **Static Class**: All methods are static for simplicity
- **Threading**: Uses `std::thread` with `detach()` for non-blocking operations
- **Callback Pattern**: Function pointers for UI state updates
- **Error Isolation**: Exceptions caught to prevent UI freezing

**Workflow:**
1. Hotkey pressed → `HandleHotkey()` called
2. Spawn background thread
3. Copy selected text
4. Call OpenRouter API
5. Replace text with transformed version
6. Update UI state

**Dependencies:**
- Windows API (user32)
- Clipboard module
- OpenRouterClient module
- C++ standard library (threading)

### 3. Clipboard Module (`Clipboard.hpp/cpp`)

**Responsibilities:**
- Windows clipboard operations
- Text encoding conversion (UTF-8 ↔ Wide String)
- Keyboard input simulation
- Cross-application text transfer

**Key Design Decisions:**
- **Static Class**: All methods are static for utility functions
- **RAII**: Proper resource management for clipboard operations
- **Encoding Support**: Full Unicode support with proper conversion
- **Input Simulation**: Uses `SendInput` for reliable keyboard simulation

**Technical Details:**
- Uses `GlobalAlloc`/`GlobalFree` for clipboard data
- Implements proper error handling for clipboard access
- Includes timing delays for reliable operation
- Supports both copy and paste operations

**Dependencies:**
- Windows API (user32, kernel32)
- C++ standard library (string handling)

### 4. OpenRouterClient Module (`OpenRouterClient.hpp/cpp`)

**Responsibilities:**
- OpenRouter API communication
- Request/response handling
- Model configuration management
- JSON parsing and response extraction

**Key Design Decisions:**
- **Static Class**: All methods are static for utility functions
- **WinHTTP**: Uses Windows native HTTP client for security
- **Environment Variables**: API key from environment for security
- **Error Handling**: Graceful failure with empty string returns

**API Configuration:**
- **Model**: `z-ai/glm-4.5-air:free`
- **Endpoint**: `https://openrouter.ai/api/v1/chat/completions`
- **Authentication**: Bearer token authentication
- **Temperature**: Mode-specific creativity settings

**Dependencies:**
- Windows API (winhttp)
- nlohmann/json library
- C++ standard library

## Data Flow

### Text Transformation Flow

1. **User Action**: User selects text and presses hotkey
2. **Hotkey Detection**: Windows sends `WM_HOTKEY` message
3. **Mode Resolution**: Hotkey ID mapped to `TransformMode`
4. **Thread Spawning**: Background thread created for processing
5. **Text Capture**: `Ctrl+C` simulated to copy selected text
6. **Encoding Conversion**: Wide string converted to UTF-8
7. **API Request**: HTTP POST to OpenRouter with transformation request
8. **Response Processing**: JSON response parsed and cleaned
9. **Text Replacement**: Transformed text placed in clipboard
10. **Text Pasting**: `Ctrl+V` simulated to replace selected text
11. **UI Update**: Processing state updated in tray icon

### Error Handling Flow

1. **Error Detection**: Exception thrown or API returns error
2. **Error Isolation**: Caught in background thread
3. **UI State Reset**: `OnProcessingEnd` callback called
4. **Silent Failure**: No user notification for most errors
5. **Graceful Degradation**: Application continues running

## Threading Model

### Main Thread
- **Responsibilities**: UI updates, message processing, system tray
- **Operations**: Window messages, tray icon updates, hotkey registration
- **Thread Safety**: All UI operations must be on main thread

### Background Threads
- **Responsibilities**: Text transformation, API calls, clipboard operations
- **Lifecycle**: Created per hotkey press, detached immediately
- **Thread Safety**: No shared state, each thread is independent
- **Error Handling**: Exceptions caught to prevent thread crashes

## Memory Management

### RAII Principles
- **Smart Pointers**: Not used (static classes, no dynamic allocation)
- **Resource Management**: Windows handles properly closed
- **String Handling**: `std::string` and `std::wstring` with automatic cleanup
- **Exception Safety**: All operations are exception-safe

### Windows Resources
- **Clipboard**: `GlobalAlloc`/`GlobalFree` for clipboard data
- **HTTP Handles**: `WinHttpCloseHandle` for all HTTP resources
- **Window Handles**: Automatic cleanup on window destruction
- **Hotkeys**: Unregistered on application exit

## Security Considerations

### API Key Management
- **Environment Variables**: API key stored in environment variable
- **No Hardcoding**: No sensitive data in source code
- **Runtime Access**: Key retrieved at runtime only

### Network Security
- **HTTPS Only**: All API communication over secure connection
- **Certificate Validation**: WinHTTP handles certificate validation
- **No Data Storage**: No sensitive data stored locally

### Input Validation
- **Text Sanitization**: API responses cleaned of quotes and whitespace
- **Error Boundaries**: All external operations wrapped in try-catch
- **Resource Limits**: No arbitrary memory allocation

## Performance Considerations

### Optimization Strategies
- **Asynchronous Processing**: Non-blocking UI during transformations
- **Minimal Memory Usage**: Static classes, no object allocation
- **Efficient String Handling**: Direct conversion without intermediate copies
- **Resource Pooling**: Reuse of HTTP connections where possible

### Bottlenecks
- **API Latency**: Network round-trip time to OpenRouter
- **Clipboard Operations**: Windows clipboard access can be slow
- **Text Conversion**: UTF-8 ↔ Wide String conversion overhead

### Scalability
- **Single Instance**: Application designed for single user
- **No Concurrency**: One transformation at a time
- **Resource Limits**: Bounded by system clipboard and API limits

## Dependencies

### System Dependencies
- **Windows 10/11**: Required for modern Windows API features
- **Visual C++ Runtime**: For C++ standard library
- **WinHTTP**: Built into Windows for HTTP communication

### Third-Party Dependencies
- **nlohmann/json**: Header-only JSON library
- **No External Libraries**: Minimal dependency footprint

### Build Dependencies
- **CMake 3.20+**: Build system
- **Visual Studio Build Tools**: C++ compiler
- **Windows SDK**: Windows API headers and libraries
