/**
 * @file HotkeyHandler.cpp
 * @brief Implementation of global hotkey management and text transformation workflow
 * @author AutoQuill Team
 * @version 1.0
 * 
 * This file implements the HotkeyHandler class methods for managing global hotkeys
 * and coordinating the text transformation workflow. It provides the interface
 * between Windows hotkey events and the text transformation system.
 */

#include "HotkeyHandler.hpp"
#include "Clipboard.hpp"
#include "OpenRouterClient.hpp"
#include <thread>

// Initialize callback pointers to null
void (*HotkeyHandler::OnProcessingStart)() = nullptr;
void (*HotkeyHandler::OnProcessingEnd)() = nullptr;

/**
 * @brief Registers all global hotkeys with Windows
 * 
 * This method registers the four main transformation hotkeys:
 * - Ctrl+Alt+G: Grammar correction
 * - Ctrl+Alt+R: Rephrase for clarity
 * - Ctrl+Alt+P: Polite tone
 * - Ctrl+Alt+M: Romantic tone
 * 
 * @param hwnd Window handle to receive hotkey messages
 * @return true if all hotkeys registered successfully, false otherwise
 * @note Returns false if any hotkey registration fails
 * @note Hotkeys may fail if already in use by another application
 * @note Should be called from the main thread
 */
bool HotkeyHandler::RegisterHotkeys(HWND hwnd) {
    bool success = true;
    
    // Use Ctrl+Alt instead of Ctrl+Shift to avoid browser conflicts
    success = success && RegisterHotKey(hwnd, ID_HK_GRAMMAR, MOD_CONTROL | MOD_ALT, 'G');
    success = success && RegisterHotKey(hwnd, ID_HK_REPHRASE, MOD_CONTROL | MOD_ALT, 'R');
    success = success && RegisterHotKey(hwnd, ID_HK_POLITE, MOD_CONTROL | MOD_ALT, 'P');
    success = success && RegisterHotKey(hwnd, ID_HK_ROMANTIC, MOD_CONTROL | MOD_ALT, 'M');
    
    return success;
}

/**
 * @brief Unregisters all global hotkeys
 * 
 * This method unregisters all hotkeys that were registered by
 * RegisterHotkeys(). Should be called when the application exits
 * to clean up system resources.
 * 
 * @param hwnd Window handle that registered the hotkeys
 * @note Safe to call even if hotkeys were not registered
 * @note Should be called from the main thread
 */
void HotkeyHandler::UnregisterHotkeys(HWND hwnd) {
    UnregisterHotKey(hwnd, ID_HK_GRAMMAR);
    UnregisterHotKey(hwnd, ID_HK_REPHRASE);
    UnregisterHotKey(hwnd, ID_HK_POLITE);
    UnregisterHotKey(hwnd, ID_HK_ROMANTIC);
}

/**
 * @brief Maps hotkey ID to transformation mode
 * 
 * This method converts a Windows hotkey ID to the corresponding
 * TransformMode enum value for processing.
 * 
 * @param id Hotkey ID from Windows WM_HOTKEY message
 * @return Corresponding TransformMode enum value
 * @note Returns TransformMode::Grammar for unknown IDs
 * @note Used internally by HandleHotkey()
 */
TransformMode HotkeyHandler::GetModeFromHotkeyId(int id) {
    switch (id) {
        case ID_HK_GRAMMAR: return TransformMode::Grammar;
        case ID_HK_REPHRASE: return TransformMode::Rephrase;
        case ID_HK_POLITE: return TransformMode::Polite;
        case ID_HK_ROMANTIC: return TransformMode::Romantic;
        default: return TransformMode::Grammar;
    }
}

/**
 * @brief Handles hotkey press and initiates text transformation
 * 
 * This method is called when a registered hotkey is pressed. It:
 * 1. Spawns a background thread for non-blocking processing
 * 2. Copies the currently selected text
 * 3. Calls the OpenRouter API for transformation
 * 4. Replaces the text with the transformed version
 * 5. Updates UI state via callbacks
 * 
 * @param mode Transformation mode to apply
 * @note Runs in a separate thread to avoid blocking the UI
 * @note Catches exceptions to prevent thread crashes
 * @note Calls OnProcessingStart and OnProcessingEnd callbacks
 */
void HotkeyHandler::HandleHotkey(TransformMode mode) {
    // Run the transformation in a separate thread to avoid blocking the UI
    std::thread([mode]() {
        try {
            // Notify UI that processing has started
            if (OnProcessingStart) {
                OnProcessingStart();
            }
            
            // Copy current selection
            if (!Clipboard::CopySelection()) {
                if (OnProcessingEnd) OnProcessingEnd();
                return;
            }
            
            // Get the text from clipboard
            std::wstring selectedText = Clipboard::GetText();
            if (selectedText.empty()) {
                if (OnProcessingEnd) OnProcessingEnd();
                return;
            }
            
            // Convert to UTF-8 for API call
            std::string utf8Text = Clipboard::WideStringToUtf8(selectedText);
            
            // Call OpenRouter API
            std::string response = OpenRouterClient::TransformText(utf8Text, mode);
            if (response.empty()) {
                if (OnProcessingEnd) OnProcessingEnd();
                return;
            }
            
            // Convert response back to wide string
            std::wstring wideResponse = Clipboard::Utf8ToWideString(response);
            
            // Set clipboard and paste
            Clipboard::SetText(wideResponse);
            Clipboard::PasteSelection();
            
            // Notify UI that processing has ended
            if (OnProcessingEnd) {
                OnProcessingEnd();
            }
            
        } catch (const std::exception& e) {
            // Error handling - notify UI that processing has ended
            if (OnProcessingEnd) {
                OnProcessingEnd();
            }
        }
    }).detach();
}
