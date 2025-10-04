# AutoQuill Usage Examples and Best Practices

## Quick Start Guide

### 1. Basic Setup

```powershell
# 1. Set your OpenRouter API key
setx OPENROUTER_API_KEY "your_openrouter_api_key_here"

# 2. Build the application
cmake -S . -B build -A x64
cmake --build build --config Release

# 3. Run the application
.\build\bin\Release\AutoQuill.exe
```

### 2. First Use

1. **Start the Application**: Run `AutoQuill.exe` from the build directory
2. **Verify Installation**: Look for the AutoQuill icon in the system tray
3. **Test Hotkeys**: Select text in any application and press `Ctrl+Alt+G`
4. **Check Status**: The tray icon will show "Processing..." during transformation

## Common Use Cases

### Grammar Correction

**Scenario**: Fixing grammar and spelling errors in documents

**Steps**:
1. Select the text with errors
2. Press `Ctrl+Alt+G`
3. Wait for the transformation (tray icon shows "Processing...")
4. The text is automatically replaced with corrected version

**Example**:
```
Original: "This is a sentance with grammer errors."
Transformed: "This is a sentence with grammar errors."
```

**Best Practices**:
- Select complete sentences for better context
- Avoid selecting text with special formatting
- Use for formal documents and emails

### Rephrasing for Clarity

**Scenario**: Making text clearer and more concise

**Steps**:
1. Select the unclear text
2. Press `Ctrl+Alt+R`
3. Review the rephrased version

**Example**:
```
Original: "The thing that I want to say is that we should probably consider the possibility of maybe doing something about this issue."
Transformed: "We should consider addressing this issue."
```

**Best Practices**:
- Use for complex or wordy sentences
- Good for technical writing
- Helps with readability improvements

### Polite Tone Conversion

**Scenario**: Making text more formal and polite

**Steps**:
1. Select the text to make polite
2. Press `Ctrl+Alt+P`
3. Review the polite version

**Example**:
```
Original: "You need to fix this immediately."
Transformed: "I would appreciate it if you could address this matter at your earliest convenience."
```

**Best Practices**:
- Use for professional communications
- Good for customer service responses
- Helps with diplomatic language

### Romantic Tone Conversion

**Scenario**: Adding romantic flair to personal messages

**Steps**:
1. Select the text to make romantic
2. Press `Ctrl+Alt+M`
3. Review the romantic version

**Example**:
```
Original: "I love you and miss you."
Transformed: "My heart aches with love for you, and every moment apart feels like an eternity."
```

**Best Practices**:
- Use for personal messages
- Good for creative writing
- Adds emotional depth to text

## Advanced Usage Patterns

### Batch Processing

**Scenario**: Processing multiple text selections

**Workflow**:
1. Process first selection with appropriate hotkey
2. Wait for completion (tray icon returns to normal)
3. Move to next selection
4. Repeat with different modes as needed

**Tips**:
- Don't start new transformation while one is processing
- Use different modes for different types of text
- Take breaks between transformations

### Integration with Different Applications

#### Microsoft Word
- **Selection**: Use mouse or keyboard to select text
- **Hotkeys**: Work seamlessly with Word's text selection
- **Formatting**: Preserves basic formatting
- **Undo**: Use Ctrl+Z to undo transformations

#### Email Clients (Outlook, Gmail)
- **Compose Mode**: Works in email composition windows
- **Draft Mode**: Can be used while drafting emails
- **Signature**: Avoid selecting signature text

#### Web Browsers (Chrome, Edge, Firefox)
- **Text Areas**: Works in text input fields
- **Comments**: Useful for social media comments
- **Forms**: Can improve form responses

#### Code Editors (VS Code, Notepad++)
- **Comments**: Great for improving code comments
- **Documentation**: Useful for README files
- **Avoid**: Don't use on actual code syntax

### Error Handling and Troubleshooting

#### Common Issues and Solutions

**Hotkeys Not Working**:
```powershell
# Check if application is running
tasklist | findstr AutoQuill

# Restart application if needed
.\build\bin\Release\AutoQuill.exe
```

**Text Not Being Replaced**:
- Ensure text is selected before pressing hotkey
- Check that target application supports clipboard operations
- Try selecting text in a different application

**API Errors**:
```powershell
# Verify API key is set
echo %OPENROUTER_API_KEY%

# Set API key if missing
setx OPENROUTER_API_KEY "your_key_here"
```

**Processing Stuck**:
- Check internet connection
- Verify API key is valid
- Restart application if needed

## Best Practices

### Text Selection Guidelines

**Do Select**:
- Complete sentences or paragraphs
- Text with clear context
- Content that needs improvement
- Formal or professional text

**Don't Select**:
- Code syntax or commands
- URLs or file paths
- Single words without context
- Text with complex formatting

### Performance Optimization

**Efficient Usage**:
- Wait for one transformation to complete before starting another
- Use appropriate mode for the text type
- Avoid very long text selections (over 1000 characters)
- Take breaks between multiple transformations

**Resource Management**:
- Close unnecessary applications to free memory
- Ensure stable internet connection
- Monitor system tray for processing status

### Security Considerations

**API Key Safety**:
- Never share your API key
- Use environment variables for storage
- Consider using a separate API key for testing
- Monitor API usage and costs

**Data Privacy**:
- Be aware that text is sent to OpenRouter API
- Avoid processing sensitive or confidential information
- Consider the privacy implications of AI processing

## Integration Examples

### With Development Workflows

**Code Documentation**:
```cpp
// Original comment
// this function does stuff with data

// After Ctrl+Alt+R
// This function processes and manipulates the input data
```

**README Files**:
```markdown
<!-- Original -->
This is a app that does things

<!-- After Ctrl+Alt+P -->
This is a professional application designed to perform specific tasks
```

### With Content Creation

**Blog Posts**:
- Use Grammar mode for proofreading
- Use Rephrase mode for clarity
- Use Polite mode for professional tone

**Social Media**:
- Use Rephrase mode for concise posts
- Use Romantic mode for personal messages
- Use Grammar mode for error correction

### With Business Communications

**Email Templates**:
- Use Polite mode for formal emails
- Use Grammar mode for error correction
- Use Rephrase mode for clarity

**Reports and Proposals**:
- Use Rephrase mode for executive summaries
- Use Grammar mode for final proofreading
- Use Polite mode for client communications

## Troubleshooting Guide

### Application Won't Start

**Symptoms**: No tray icon appears, application exits immediately

**Solutions**:
1. Check Windows version (requires Windows 10/11)
2. Verify Visual C++ Redistributable is installed
3. Run as administrator if needed
4. Check antivirus software blocking the application

### Hotkeys Not Responding

**Symptoms**: Pressing hotkeys does nothing

**Solutions**:
1. Check if another application is using the same hotkeys
2. Verify the application is running (check system tray)
3. Try running as administrator
4. Restart the application

### Text Not Being Transformed

**Symptoms**: Hotkey works but text doesn't change

**Solutions**:
1. Ensure text is selected before pressing hotkey
2. Check that the application supports clipboard operations
3. Verify API key is set correctly
4. Check internet connection

### API Errors

**Symptoms**: Processing starts but fails, no transformation occurs

**Solutions**:
1. Verify `OPENROUTER_API_KEY` environment variable
2. Check API key validity and credits
3. Ensure internet connection is stable
4. Check OpenRouter service status

### Performance Issues

**Symptoms**: Slow processing, application freezes

**Solutions**:
1. Avoid very long text selections
2. Wait for one transformation to complete
3. Close unnecessary applications
4. Check system resources

## Customization and Extension

### Adding New Transformation Modes

To add a new transformation mode:

1. **Add to TransformMode enum**:
```cpp
enum class TransformMode {
    Grammar,
    Rephrase,
    Polite,
    Romantic,
    YourNewMode  // Add here
};
```

2. **Add hotkey registration**:
```cpp
// In HotkeyHandler::RegisterHotkeys()
RegisterHotKey(hwnd, ID_HK_YOUR_MODE, MOD_CONTROL | MOD_ALT, 'Y');
```

3. **Add mode handling**:
```cpp
// In HotkeyHandler::GetModeFromHotkeyId()
case ID_HK_YOUR_MODE: return TransformMode::YourNewMode;
```

4. **Add prompt and temperature**:
```cpp
// In OpenRouterClient::GetModePrompt()
case TransformMode::YourNewMode:
    return "Your custom prompt here";
```

### Modifying API Settings

**Change Model**:
```cpp
// In OpenRouterClient::TransformText()
std::string requestBody = nlohmann::buildRequest(
    "your-preferred-model",  // Change this
    systemPrompt, 
    userPrompt, 
    temperature
);
```

**Adjust Temperature**:
```cpp
// In OpenRouterClient::GetModeTemperature()
case TransformMode::YourMode: 
    return 0.8;  // Adjust creativity level
```

**Modify Prompts**:
```cpp
// In OpenRouterClient::GetModePrompt()
case TransformMode::Grammar:
    return "Your custom grammar prompt here";
```

## Monitoring and Logging

### System Tray Indicators

**Normal State**: Shows "AutoQuill - Text Transformer"
**Processing State**: Shows "AutoQuill - Processing..."
**Error State**: Returns to normal state (no error indication)

### Debugging Tips

**Enable Console Output** (for debugging):
```cpp
// Add to main.cpp for debugging
AllocConsole();
freopen_s(&pCout, "CONOUT$", "w", stdout);
```

**Check API Responses**:
```cpp
// Add logging in OpenRouterClient::MakeHttpRequest()
std::cout << "API Response: " << response << std::endl;
```

**Monitor Hotkey Registration**:
```cpp
// Add logging in HotkeyHandler::RegisterHotkeys()
std::cout << "Hotkey registration result: " << success << std::endl;
```
