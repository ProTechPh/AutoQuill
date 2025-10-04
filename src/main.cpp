/**
 * @file main.cpp
 * @brief Main application entry point and Windows message handling for AutoQuill
 * @author AutoQuill Team
 * @version 1.0
 * 
 * This file contains the main application logic including:
 * - Windows application entry point (WinMain)
 * - System tray icon management
 * - Window message processing
 * - UI state management and callbacks
 * - Application lifecycle management
 */

// Enable Unicode before including Windows headers
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <shellapi.h>
#include "HotkeyHandler.hpp"
#include <string>

// Window class name for the hidden window
const wchar_t* WINDOW_CLASS_NAME = L"AutoQuillWindow";

// System tray icon configuration
#define TRAY_ICON_ID 1                    ///< Unique ID for the tray icon
#define WM_TRAYICON (WM_USER + 1)         ///< Custom message for tray icon events

// Context menu item IDs
#define ID_TRAY_EXIT 1001                 ///< Exit application menu item
#define ID_TRAY_INFO 1002                 ///< Show hotkey info menu item
#define ID_TRAY_ABOUT 1003                ///< Show about dialog menu item

// Help hotkey ID (alternative to tray menu)
#define ID_HK_RIGHT_CLICK 1004            ///< Help hotkey (Ctrl+Alt+H or Ctrl+Win+H)

// Global application state
HWND g_hWnd = nullptr;                    ///< Main window handle (hidden)
NOTIFYICONDATA g_nid = {};                ///< System tray icon data structure
bool g_isProcessing = false;              ///< Current processing state flag

// Forward declarations for window procedure and utility functions
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void CreateTrayIcon();
void ShowTrayMenu();
void ShowHotkeyInfo();
void ShowAbout();
void UpdateTrayIcon(bool isProcessing);
void Cleanup();

/**
 * @brief Main application entry point
 * 
 * This function initializes the AutoQuill application, sets up the system tray icon,
 * registers global hotkeys, and starts the message loop. The application runs as
 * a background service with no visible window, only a system tray icon.
 * 
 * @param hInstance Application instance handle
 * @param hPrevInstance Previous instance handle (unused in Win32)
 * @param lpCmdLine Command line arguments (unused)
 * @param nCmdShow Window show state (unused, window is hidden)
 * @return Application exit code (0 for success, 1 for failure)
 * 
 * @note The application creates a hidden window to receive system messages
 * @note Global hotkeys are registered for text transformation
 * @note System tray icon provides user interface and status indication
 * @note Application runs until user exits via tray menu or hotkey
 */
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // Register window class for the hidden window
    WNDCLASSEX wc = {};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = WINDOW_CLASS_NAME;
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    
    if (!RegisterClassEx(&wc)) {
        return 1;
    }
    
    // Create hidden window for message processing
    g_hWnd = CreateWindowEx(
        0,
        WINDOW_CLASS_NAME,
        L"AutoQuill",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 400, 300,
        nullptr, nullptr, hInstance, nullptr
    );
    
    if (!g_hWnd) {
        return 1;
    }
    
    // Create system tray icon
    CreateTrayIcon();
    
    // Set up callbacks for processing state updates
    HotkeyHandler::OnProcessingStart = []() {
        UpdateTrayIcon(true);
    };
    HotkeyHandler::OnProcessingEnd = []() {
        UpdateTrayIcon(false);
    };
    
    // Register main transformation hotkeys
    if (!HotkeyHandler::RegisterHotkeys(g_hWnd)) {
        MessageBox(nullptr, L"Failed to register hotkeys. Some may be in use.", L"AutoQuill", MB_OK | MB_ICONWARNING);
    }
    
    // Register help hotkey (Ctrl+Alt+H for Help/Hotkeys)
    if (!RegisterHotKey(g_hWnd, ID_HK_RIGHT_CLICK, MOD_CONTROL | MOD_ALT, 'H')) {
        // If Ctrl+Alt+H is taken, try Ctrl+Win+H
        if (!RegisterHotKey(g_hWnd, ID_HK_RIGHT_CLICK, MOD_CONTROL | MOD_WIN, 'H')) {
            // If that's also taken, just show a message
            MessageBox(nullptr, L"Could not register help hotkey (Ctrl+Alt+H or Ctrl+Win+H). Use tray menu for hotkey info.", L"AutoQuill", MB_OK | MB_ICONINFORMATION);
        }
    }
    
    if (HotkeyHandler::RegisterHotkeys(g_hWnd)) {
        // Show startup notification with hotkeys
        Shell_NotifyIcon(NIM_MODIFY, &g_nid);
        
        // Show balloon tip with hotkey info
        NOTIFYICONDATA nid = g_nid;
        nid.uFlags = NIF_INFO;
        nid.dwInfoFlags = NIIF_INFO;
        wcscpy_s(nid.szInfoTitle, L"AutoQuill Started");
        wcscpy_s(nid.szInfo, L"Hotkeys: Ctrl+Alt+G/R/P/M\nHelp: Ctrl+Alt+H\nRight-click tray icon for menu");
        Shell_NotifyIcon(NIM_MODIFY, &nid);
    }
    
    // Main message loop - processes Windows messages
    MSG msg = {};
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    // Cleanup resources before exit
    Cleanup();
    return 0;
}

/**
 * @brief Main window procedure for handling Windows messages
 * 
 * This function processes all Windows messages sent to the hidden window,
 * including hotkey events, system tray interactions, and menu commands.
 * It serves as the central message dispatcher for the application.
 * 
 * @param hwnd Window handle receiving the message
 * @param uMsg Message identifier
 * @param wParam First message parameter
 * @param lParam Second message parameter
 * @return Message processing result
 * 
 * @note Handles WM_HOTKEY for transformation hotkeys and help hotkey
 * @note Handles WM_TRAYICON for system tray interactions
 * @note Handles WM_COMMAND for context menu selections
 * @note Forwards unhandled messages to DefWindowProc
 */
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_HOTKEY: {
            if (wParam == ID_HK_RIGHT_CLICK) {
                // Show hotkey info directly
                ShowHotkeyInfo();
            } else {
                // Handle transformation hotkeys
                TransformMode mode = HotkeyHandler::GetModeFromHotkeyId(static_cast<int>(wParam));
                HotkeyHandler::HandleHotkey(mode);
            }
            break;
        }
        
        case WM_TRAYICON: {
            switch (lParam) {
                case WM_RBUTTONUP:
                    // Right-click on tray icon - show context menu
                    ShowTrayMenu();
                    break;
                case WM_LBUTTONDBLCLK:
                    // Double-click on tray icon - could show settings or about dialog
                    break;
            }
            break;
        }
        
        case WM_COMMAND: {
            // Handle context menu commands
            switch (LOWORD(wParam)) {
                case ID_TRAY_EXIT:
                    // Exit application
                    PostQuitMessage(0);
                    break;
                case ID_TRAY_INFO:
                    // Show hotkey information
                    ShowHotkeyInfo();
                    break;
                case ID_TRAY_ABOUT:
                    // Show about dialog
                    ShowAbout();
                    break;
            }
            break;
        }
        
        case WM_DESTROY:
            // Window is being destroyed - exit application
            PostQuitMessage(0);
            break;
            
        default:
            // Forward unhandled messages to default window procedure
            return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    
    return 0;
}

/**
 * @brief Creates and adds the system tray icon
 * 
 * This function initializes the system tray icon with the appropriate
 * properties and adds it to the system tray. The icon serves as the
 * main user interface for the application.
 * 
 * @note Uses the default application icon
 * @note Sets up callback message handling for tray interactions
 * @note Tooltip shows "AutoQuill - Text Transformer"
 */
void CreateTrayIcon() {
    g_nid.cbSize = sizeof(NOTIFYICONDATA);
    g_nid.hWnd = g_hWnd;
    g_nid.uID = TRAY_ICON_ID;
    g_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    g_nid.uCallbackMessage = WM_TRAYICON;
    g_nid.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    wcscpy_s(g_nid.szTip, L"AutoQuill - Text Transformer");
    
    Shell_NotifyIcon(NIM_ADD, &g_nid);
}

/**
 * @brief Shows the system tray context menu
 * 
 * This function creates and displays a popup context menu when the user
 * right-clicks on the system tray icon. The menu includes status information,
 * hotkey reference, about dialog, and exit option.
 * 
 * @note Shows processing status if transformation is in progress
 * @note Menu appears at cursor position
 * @note Automatically destroys menu after use
 */
void ShowTrayMenu() {
    POINT pt;
    GetCursorPos(&pt);
    
    HMENU hMenu = CreatePopupMenu();
    
    // Add status indicator
    if (g_isProcessing) {
        AppendMenu(hMenu, MF_STRING | MF_DISABLED, 0, L"[Processing...]");
        AppendMenu(hMenu, MF_SEPARATOR, 0, nullptr);
    }
    
    // Add hotkey info
    AppendMenu(hMenu, MF_STRING, ID_TRAY_INFO, L"Hotkeys");
    AppendMenu(hMenu, MF_STRING, ID_TRAY_ABOUT, L"About");
    AppendMenu(hMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenu(hMenu, MF_STRING, ID_TRAY_EXIT, L"Exit");
    
    // Set foreground window to ensure menu closes properly
    SetForegroundWindow(g_hWnd);
    
    TrackPopupMenu(hMenu, TPM_RIGHTBUTTON, pt.x, pt.y, 0, g_hWnd, nullptr);
    
    DestroyMenu(hMenu);
}

/**
 * @brief Shows hotkey information dialog
 * 
 * This function displays a message box with all available hotkeys
 * and usage instructions. It can be accessed via the tray menu
 * or the help hotkey (Ctrl+Alt+H).
 * 
 * @note Shows all transformation hotkeys and their functions
 * @note Includes usage instructions for new users
 * @note Modal dialog that blocks until user closes it
 */
void ShowHotkeyInfo() {
    std::wstring message = L"AutoQuill Hotkeys:\n\n"
                          L"Ctrl+Alt+G - Grammar correction\n"
                          L"Ctrl+Alt+R - Rephrase for clarity\n"
                          L"Ctrl+Alt+P - Polite tone\n"
                          L"Ctrl+Alt+M - Romantic tone\n"
                          L"Ctrl+Alt+H - Show this help (or Ctrl+Win+H)\n\n"
                          L"Select text in any application and press a hotkey to transform it!";
    
    MessageBox(g_hWnd, message.c_str(), L"AutoQuill Hotkeys", MB_OK | MB_ICONINFORMATION);
}

/**
 * @brief Shows about dialog with application information
 * 
 * This function displays a message box with application version,
 * features, and technical details. It provides users with
 * information about the application and its capabilities.
 * 
 * @note Shows version number and build information
 * @note Lists all transformation features
 * @note Includes technical details about API and implementation
 */
void ShowAbout() {
    std::wstring message = L"AutoQuill v1.0\n\n"
                          L"AI-powered text transformer for Windows\n"
                          L"Uses OpenRouter API with GLM-4.5-Air model\n\n"
                          L"Select text and use hotkeys to:\n"
                          L"- Fix grammar and spelling\n"
                          L"- Rephrase for clarity\n"
                          L"- Make text polite and formal\n"
                          L"- Add romantic tone\n\n"
                          L"Built with C++17 and Windows API";
    
    MessageBox(g_hWnd, message.c_str(), L"About AutoQuill", MB_OK | MB_ICONINFORMATION);
}

/**
 * @brief Updates the system tray icon tooltip based on processing state
 * 
 * This function updates the tray icon tooltip to show the current
 * processing state. It's called by the HotkeyHandler callbacks
 * to provide visual feedback during text transformation.
 * 
 * @param isProcessing true if transformation is in progress, false otherwise
 * @note Updates global processing state flag
 * @note Changes tooltip text to indicate processing status
 * @note Called from background threads via callbacks
 */
void UpdateTrayIcon(bool isProcessing) {
    g_isProcessing = isProcessing;
    
    // Update tooltip
    if (isProcessing) {
        wcscpy_s(g_nid.szTip, L"AutoQuill - Processing...");
    } else {
        wcscpy_s(g_nid.szTip, L"AutoQuill - Text Transformer");
    }
    
    // Update the tray icon
    Shell_NotifyIcon(NIM_MODIFY, &g_nid);
}

/**
 * @brief Cleans up application resources before exit
 * 
 * This function performs cleanup operations when the application
 * is shutting down, including unregistering hotkeys and removing
 * the system tray icon.
 * 
 * @note Unregisters all global hotkeys to free system resources
 * @note Removes system tray icon to clean up UI
 * @note Safe to call multiple times
 * @note Called automatically on application exit
 */
void Cleanup() {
    // Unregister hotkeys
    if (g_hWnd) {
        HotkeyHandler::UnregisterHotkeys(g_hWnd);
        UnregisterHotKey(g_hWnd, ID_HK_RIGHT_CLICK);
    }
    
    // Remove tray icon
    Shell_NotifyIcon(NIM_DELETE, &g_nid);
}
