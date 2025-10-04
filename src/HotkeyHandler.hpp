/**
 * @file HotkeyHandler.hpp
 * @brief Global hotkey management and text transformation workflow for AutoQuill
 * @author AutoQuill Team
 * @version 1.0
 * 
 * This header defines the HotkeyHandler class which manages global hotkey
 * registration and coordinates the text transformation workflow. It provides
 * the interface between Windows hotkey events and the text transformation
 * system, including callback support for UI state updates.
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

/**
 * @enum TransformMode
 * @brief Defines the available text transformation modes
 * 
 * Each mode corresponds to a different type of text transformation
 * and uses different AI prompts and temperature settings.
 */
enum class TransformMode {
    Grammar,    ///< Fix grammar and spelling errors
    Rephrase,   ///< Rephrase text for clarity and concision
    Polite,     ///< Rewrite text in formal, polite tone
    Romantic    ///< Rewrite text in tasteful, romantic tone
};

/**
 * @class HotkeyHandler
 * @brief Manages global hotkeys and text transformation workflow
 * 
 * The HotkeyHandler class provides static methods for:
 * - Registering and unregistering global hotkeys
 * - Mapping hotkey IDs to transformation modes
 * - Coordinating the text transformation workflow
 * - Managing UI state callbacks
 * 
 * This class uses a callback pattern to notify the UI of processing state
 * changes, allowing the tray icon to show processing status.
 * 
 * @note All methods are static for simplicity
 * @note Uses std::thread for non-blocking text transformation
 * @note Thread-safe for hotkey registration/unregistration
 */
class HotkeyHandler {
public:
    // Hotkey ID constants - must match Windows hotkey registration IDs
    static constexpr int ID_HK_GRAMMAR = 1;   ///< Ctrl+Alt+G hotkey ID
    static constexpr int ID_HK_REPHRASE = 2;  ///< Ctrl+Alt+R hotkey ID
    static constexpr int ID_HK_POLITE = 3;    ///< Ctrl+Alt+P hotkey ID
    static constexpr int ID_HK_ROMANTIC = 4;  ///< Ctrl+Alt+M hotkey ID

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
    static bool RegisterHotkeys(HWND hwnd);
    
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
    static void UnregisterHotkeys(HWND hwnd);
    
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
    static TransformMode GetModeFromHotkeyId(int id);
    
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
    static void HandleHotkey(TransformMode mode);
    
    // UI state callback function pointers
    /**
     * @brief Callback function called when text transformation starts
     * 
     * This callback is called at the beginning of text transformation
     * to allow the UI to update its state (e.g., show processing indicator).
     * 
     * @note Set by the main application to update tray icon
     * @note Called from the background transformation thread
     * @note Should be thread-safe if accessing shared UI state
     */
    static void (*OnProcessingStart)();
    
    /**
     * @brief Callback function called when text transformation ends
     * 
     * This callback is called at the end of text transformation
     * to allow the UI to update its state (e.g., hide processing indicator).
     * 
     * @note Set by the main application to update tray icon
     * @note Called from the background transformation thread
     * @note Should be thread-safe if accessing shared UI state
     */
    static void (*OnProcessingEnd)();
};
