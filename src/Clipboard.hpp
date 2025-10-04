/**
 * @file Clipboard.hpp
 * @brief Clipboard operations and text encoding utilities for AutoQuill
 * @author AutoQuill Team
 * @version 1.0
 * 
 * This header defines the Clipboard class which handles all clipboard operations
 * and text encoding conversions required for cross-application text transformation.
 * The class provides static methods for copying/pasting text and converting
 * between UTF-8 and wide string encodings.
 */

#pragma once

// Enable Unicode before including Windows headers
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <string>
#include <vector>

/**
 * @class Clipboard
 * @brief Handles Windows clipboard operations and text encoding conversions
 * 
 * The Clipboard class provides static methods for:
 * - Copying and pasting text using keyboard simulation
 * - Reading and writing text to/from the Windows clipboard
 * - Converting between UTF-8 and wide string encodings
 * 
 * This class is designed to work across all Windows applications by simulating
 * keyboard input (Ctrl+C, Ctrl+V) rather than using application-specific APIs.
 * 
 * @note All methods are static and thread-safe for clipboard operations
 * @note Wide string operations are used for full Unicode support
 */
class Clipboard {
public:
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
    static bool CopySelection();
    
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
    static bool PasteSelection();
    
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
    static std::wstring GetText();
    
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
    static bool SetText(const std::wstring& text);
    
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
    static std::string WideStringToUtf8(const std::wstring& wide);
    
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
    static std::wstring Utf8ToWideString(const std::string& utf8);

private:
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
    static void SendChord(const std::vector<WORD>& modifiers, WORD key);
};
