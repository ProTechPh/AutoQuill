/**
 * @file Clipboard.cpp
 * @brief Implementation of clipboard operations and text encoding utilities
 * @author AutoQuill Team
 * @version 1.0
 * 
 * This file implements the Clipboard class methods for Windows clipboard
 * operations and text encoding conversions. It provides the core functionality
 * for copying/pasting text and converting between UTF-8 and wide string encodings.
 */

#include "Clipboard.hpp"
#include <vector>
#include <codecvt>
#include <locale>

/**
 * @brief Simulates Ctrl+C to copy the currently selected text
 * 
 * This method sends keyboard input to simulate the copy operation,
 * which works across all Windows applications that support text selection.
 * 
 * @return true if the keyboard input was sent successfully
 * @note This method does not verify that text was actually copied
 * @note Includes an 80ms delay to allow the copy operation to complete
 */
bool Clipboard::CopySelection() {
    SendChord({VK_CONTROL}, 'C');
    Sleep(80); // Brief delay to allow copy to complete
    return true;
}

/**
 * @brief Simulates Ctrl+V to paste text from the clipboard
 * 
 * This method sends keyboard input to simulate the paste operation,
 * which works across all Windows applications that support text input.
 * 
 * @return true if the keyboard input was sent successfully
 * @note This method does not verify that text was actually pasted
 * @note The text to be pasted must already be in the clipboard
 */
bool Clipboard::PasteSelection() {
    SendChord({VK_CONTROL}, 'V');
    return true;
}

/**
 * @brief Retrieves text from the Windows clipboard
 * 
 * This method opens the clipboard, retrieves the text data, and returns
 * it as a wide string for full Unicode support.
 * 
 * @return Wide string containing clipboard text, empty string on failure
 * @note Returns empty string if clipboard cannot be opened or locked
 * @note Thread-safe for clipboard operations
 * @note Caller must ensure clipboard is not locked by another application
 */
std::wstring Clipboard::GetText() {
    if (!OpenClipboard(nullptr)) {
        return L"";
    }
    
    HANDLE hData = GetClipboardData(CF_UNICODETEXT);
    if (hData == nullptr) {
        CloseClipboard();
        return L"";
    }
    
    wchar_t* pszText = static_cast<wchar_t*>(GlobalLock(hData));
    if (pszText == nullptr) {
        CloseClipboard();
        return L"";
    }
    
    std::wstring text(pszText);
    GlobalUnlock(hData);
    CloseClipboard();
    
    return text;
}

/**
 * @brief Sets text in the Windows clipboard
 * 
 * This method opens the clipboard, allocates memory for the text data,
 * and sets it as the clipboard content.
 * 
 * @param text Wide string to place in the clipboard
 * @return true if successful, false on failure
 * @note Returns false if clipboard cannot be opened or memory allocation fails
 * @note Thread-safe for clipboard operations
 * @note The text will be available to all applications
 */
bool Clipboard::SetText(const std::wstring& text) {
    if (!OpenClipboard(nullptr)) {
        return false;
    }
    
    EmptyClipboard();
    
    size_t size = (text.length() + 1) * sizeof(wchar_t);
    HANDLE hData = GlobalAlloc(GMEM_MOVEABLE, size);
    if (hData == nullptr) {
        CloseClipboard();
        return false;
    }
    
    wchar_t* pszText = static_cast<wchar_t*>(GlobalLock(hData));
    if (pszText == nullptr) {
        GlobalFree(hData);
        CloseClipboard();
        return false;
    }
    
    wcscpy_s(pszText, text.length() + 1, text.c_str());
    GlobalUnlock(hData);
    
    SetClipboardData(CF_UNICODETEXT, hData);
    CloseClipboard();
    
    return true;
}

/**
 * @brief Converts wide string to UTF-8 encoding
 * 
 * This method converts a Windows wide string to UTF-8 encoding,
 * which is required for API communication with OpenRouter.
 * 
 * @param wide Wide string to convert
 * @return UTF-8 encoded string
 * @note Returns empty string on conversion failure
 * @note Uses Windows API WideCharToMultiByte for conversion
 * @note Handles all Unicode characters properly
 */
std::string Clipboard::WideStringToUtf8(const std::wstring& wide) {
    if (wide.empty()) return "";
    
    int size = WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (size <= 0) return "";
    
    std::string utf8(size - 1, 0);
    WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), -1, &utf8[0], size, nullptr, nullptr);
    
    return utf8;
}

/**
 * @brief Converts UTF-8 string to wide string encoding
 * 
 * This method converts a UTF-8 string to Windows wide string encoding,
 * which is required for clipboard operations and Windows API calls.
 * 
 * @param utf8 UTF-8 encoded string to convert
 * @return Wide string
 * @note Returns empty string on conversion failure
 * @note Uses Windows API MultiByteToWideChar for conversion
 * @note Handles all Unicode characters properly
 */
std::wstring Clipboard::Utf8ToWideString(const std::string& utf8) {
    if (utf8.empty()) return L"";
    
    int size = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, nullptr, 0);
    if (size <= 0) return L"";
    
    std::wstring wide(size - 1, 0);
    MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, &wide[0], size);
    
    return wide;
}

/**
 * @brief Sends a keyboard chord (modifier keys + main key)
 * 
 * This method simulates pressing multiple keys simultaneously,
 * such as Ctrl+C or Ctrl+V, by sending key down and key up events
 * in the correct sequence.
 * 
 * @param modifiers Vector of modifier keys (e.g., VK_CONTROL, VK_ALT)
 * @param key Main key to press (e.g., 'C', 'V')
 * @note Modifier keys are pressed first, then main key, then released in reverse order
 * @note Uses SendInput API for reliable keyboard simulation
 * @note Works across all Windows applications
 */
void Clipboard::SendChord(const std::vector<WORD>& modifiers, WORD key) {
    std::vector<INPUT> inputs;
    
    // Key down events for modifiers
    for (WORD modifier : modifiers) {
        INPUT input = {};
        input.type = INPUT_KEYBOARD;
        input.ki.wVk = modifier;
        inputs.push_back(input);
    }
    
    // Key down for main key
    INPUT keyDown = {};
    keyDown.type = INPUT_KEYBOARD;
    keyDown.ki.wVk = key;
    inputs.push_back(keyDown);
    
    // Key up for main key
    INPUT keyUp = {};
    keyUp.type = INPUT_KEYBOARD;
    keyUp.ki.wVk = key;
    keyUp.ki.dwFlags = KEYEVENTF_KEYUP;
    inputs.push_back(keyUp);
    
    // Key up events for modifiers (in reverse order)
    for (auto it = modifiers.rbegin(); it != modifiers.rend(); ++it) {
        INPUT input = {};
        input.type = INPUT_KEYBOARD;
        input.ki.wVk = *it;
        input.ki.dwFlags = KEYEVENTF_KEYUP;
        inputs.push_back(input);
    }
    
    SendInput(static_cast<UINT>(inputs.size()), inputs.data(), sizeof(INPUT));
}
