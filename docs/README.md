# AutoQuill Documentation

Welcome to the comprehensive documentation for AutoQuill, a Windows C++ application that provides AI-powered text transformation through global hotkeys.

## Documentation Overview

This documentation provides complete coverage of the AutoQuill codebase, including API references, architecture details, usage examples, and implementation guides.

## Documentation Structure

### 📚 [API Reference](API_REFERENCE.md)
Complete API documentation for all classes and methods:
- **Clipboard Class**: Windows clipboard operations and text encoding
- **HotkeyHandler Class**: Global hotkey management and workflow coordination
- **OpenRouterClient Class**: OpenRouter API communication and text transformation
- **TransformMode Enum**: Available transformation modes
- **Error Handling**: Common error scenarios and solutions
- **Thread Safety**: Threading model and safety considerations
- **Memory Management**: RAII principles and resource management

### 🏗️ [Architecture Documentation](ARCHITECTURE.md)
Detailed system architecture and design decisions:
- **System Overview**: High-level application architecture
- **Component Details**: In-depth analysis of each module
- **Data Flow**: Text transformation workflow diagrams
- **Threading Model**: Main thread vs background thread responsibilities
- **Memory Management**: Resource allocation and cleanup strategies
- **Security Considerations**: API key management and data privacy
- **Performance Considerations**: Optimization strategies and bottlenecks
- **Dependencies**: System and third-party dependencies

### 📖 [Usage Examples](USAGE_EXAMPLES.md)
Comprehensive usage guide with examples and best practices:
- **Quick Start Guide**: Setup and first use instructions
- **Common Use Cases**: Real-world examples for each transformation mode
- **Advanced Usage Patterns**: Batch processing and integration techniques
- **Integration Examples**: Working with different applications
- **Best Practices**: Text selection guidelines and performance optimization
- **Troubleshooting Guide**: Common issues and solutions
- **Customization Guide**: Adding new modes and modifying settings

## Key Features

### 🔧 Core Functionality
- **Global Hotkeys**: Works from any Windows application
- **AI-Powered Transformation**: Uses OpenRouter API with GLM-4.5-Air model
- **System Tray Integration**: Non-intrusive background operation
- **Unicode Support**: Full international text support
- **Real-time Processing**: Visual feedback during transformation

### ⌨️ Available Hotkeys
- `Ctrl+Alt+G` - Grammar correction and spelling fixes
- `Ctrl+Alt+R` - Rephrase for clarity and concision
- `Ctrl+Alt+P` - Rewrite in polite, formal tone
- `Ctrl+Alt+M` - Rewrite in romantic tone
- `Ctrl+Alt+H` - Show hotkey help (or `Ctrl+Win+H`)

### 🎯 Transformation Modes
- **Grammar**: Fixes grammar and spelling errors (Temperature: 0.2)
- **Rephrase**: Improves clarity and concision (Temperature: 0.5)
- **Polite**: Converts to formal, polite tone (Temperature: 0.4)
- **Romantic**: Adds tasteful romantic flair (Temperature: 0.7)

## Technical Specifications

### 🛠️ Technology Stack
- **Language**: C++17
- **UI Framework**: Native Windows API
- **HTTP Client**: WinHTTP
- **JSON Parsing**: nlohmann/json
- **Threading**: std::thread
- **Build System**: CMake 3.20+

### 🔒 Security Features
- **Environment Variable API Key**: Secure credential storage
- **HTTPS Communication**: Encrypted API communication
- **No Data Storage**: No sensitive data stored locally
- **Input Validation**: Proper error handling and validation

### 📊 Performance Characteristics
- **Asynchronous Processing**: Non-blocking UI during transformations
- **Minimal Memory Usage**: Static classes with no dynamic allocation
- **Efficient String Handling**: Direct conversion without intermediate copies
- **Resource Management**: Proper cleanup of Windows resources

## Getting Started

### Prerequisites
- Windows 10/11
- Visual Studio Build Tools or Visual Studio 2019+
- CMake 3.20+
- OpenRouter API key

### Quick Setup
```powershell
# 1. Set your API key
setx OPENROUTER_API_KEY "your_openrouter_api_key_here"

# 2. Build the application
cmake -S . -B build -A x64
cmake --build build --config Release

# 3. Run the application
.\build\bin\Release\AutoQuill.exe
```

## Development

### Code Organization
- **Header Files** (`*.hpp`): Class declarations and interfaces
- **Implementation Files** (`*.cpp`): Method implementations
- **Main Application** (`main.cpp`): Windows application entry point
- **Modular Design**: Clear separation of concerns

### Documentation Standards
- **Doxygen Comments**: Comprehensive inline documentation
- **API Documentation**: Complete method signatures and parameters
- **Usage Examples**: Real-world code examples
- **Architecture Diagrams**: Visual system representation

## Support and Contributing

### Troubleshooting
- Check the [Usage Examples](USAGE_EXAMPLES.md) for common issues
- Review the [API Reference](API_REFERENCE.md) for technical details
- Consult the [Architecture Documentation](ARCHITECTURE.md) for system understanding

### Contributing
- Follow the established coding standards
- Add comprehensive documentation for new features
- Include usage examples and test cases
- Update relevant documentation files

## License

This project is provided as-is for educational and personal use.

---

For detailed information about specific components, please refer to the individual documentation files linked above. Each document provides comprehensive coverage of its respective area with examples, best practices, and technical details.
