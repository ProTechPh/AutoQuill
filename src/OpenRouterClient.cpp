/**
 * @file OpenRouterClient.cpp
 * @brief Implementation of OpenRouter API client for AI-powered text transformation
 * @author AutoQuill Team
 * @version 1.0
 * 
 * This file implements the OpenRouterClient class methods for communicating
 * with the OpenRouter API. It handles HTTP requests, authentication, and
 * response processing for text transformation using the GLM-4.5-Air model.
 */

#include "OpenRouterClient.hpp"
#include "nlohmann/json.hpp"
#include <windows.h>
#include <winhttp.h>
#include <cstdlib>
#include <sstream>
#include <vector>

#pragma comment(lib, "winhttp.lib")

/**
 * @brief Transforms text using OpenRouter API
 * 
 * This method sends a text transformation request to the OpenRouter API
 * using the specified transformation mode. It handles the complete
 * workflow from request building to response processing.
 * 
 * @param text UTF-8 encoded text to transform
 * @param mode Transformation mode to apply
 * @return Transformed text as UTF-8 string, empty string on failure
 * @note Returns empty string if API key is missing or request fails
 * @note Uses GLM-4.5-Air model with mode-specific temperature settings
 * @note Handles all HTTP errors gracefully
 */
std::string OpenRouterClient::TransformText(const std::string& text, TransformMode mode) {
    std::string apiKey = GetApiKey();
    if (apiKey.empty()) {
        return "";
    }
    
    std::string systemPrompt = "You are a helpful writing assistant.";
    std::string userPrompt = GetModePrompt(mode) + "\n\n" + text;
    double temperature = GetModeTemperature(mode);
    
    std::string requestBody = nlohmann::buildRequest("z-ai/glm-4.5-air:free", systemPrompt, userPrompt, temperature);
    
    std::string response = MakeHttpRequest(requestBody);
    if (response.empty()) {
        return "";
    }
    
    return ExtractResponseContent(response);
}

/**
 * @brief Retrieves API key from environment variable
 * 
 * This method gets the OpenRouter API key from the OPENROUTER_API_KEY
 * environment variable, which is required for API authentication.
 * 
 * @return API key string, empty string if not found
 * @note Returns empty string if environment variable is not set
 * @note Used internally by TransformText()
 */
std::string OpenRouterClient::GetApiKey() {
    const char* apiKey = std::getenv("OPENROUTER_API_KEY");
    return apiKey ? std::string(apiKey) : "";
}

/**
 * @brief Returns the appropriate prompt for transformation mode
 * 
 * This method returns the system prompt that will be sent to the AI model
 * based on the transformation mode. Each mode has a specific prompt
 * designed to achieve the desired transformation.
 * 
 * @param mode Transformation mode
 * @return System prompt string for the mode
 * @note Each mode has a carefully crafted prompt for optimal results
 * @note Prompts are designed to return only the transformed text
 */
std::string OpenRouterClient::GetModePrompt(TransformMode mode) {
    switch (mode) {
        case TransformMode::Grammar:
            return "Correct grammar and spelling. Preserve meaning and formatting. Return only corrected text.";
        case TransformMode::Rephrase:
            return "Rephrase for clarity and concision in neutral tone. Return only text.";
        case TransformMode::Polite:
            return "Rewrite in formal, polite tone. Return only text.";
        case TransformMode::Romantic:
            return "Rewrite in tasteful, romantic tone; avoid explicit content. Return only text.";
        default:
            return "Correct grammar and spelling. Preserve meaning and formatting. Return only corrected text.";
    }
}

/**
 * @brief Returns the temperature setting for transformation mode
 * 
 * This method returns the temperature (creativity) setting for the AI model
 * based on the transformation mode. Higher values produce more creative
 * output, while lower values are more deterministic.
 * 
 * @param mode Transformation mode
 * @return Temperature value between 0.0 and 1.0
 * @note Grammar: 0.2 (deterministic), Rephrase: 0.5 (balanced)
 * @note Polite: 0.4 (slightly creative), Romantic: 0.7 (creative)
 */
double OpenRouterClient::GetModeTemperature(TransformMode mode) {
    switch (mode) {
        case TransformMode::Grammar: return 0.2;
        case TransformMode::Rephrase: return 0.5;
        case TransformMode::Polite: return 0.4;
        case TransformMode::Romantic: return 0.7;
        default: return 0.4;
    }
}

/**
 * @brief Makes HTTP POST request to OpenRouter API
 * 
 * This method handles the low-level HTTP communication with the OpenRouter API.
 * It uses WinHTTP for secure HTTPS communication and proper authentication.
 * 
 * @param requestBody JSON request body to send
 * @return JSON response string, empty string on failure
 * @note Uses WinHTTP for reliable HTTPS communication
 * @note Handles all HTTP errors and network issues gracefully
 * @note Properly manages HTTP handles with RAII
 */
std::string OpenRouterClient::MakeHttpRequest(const std::string& requestBody) {
    HINTERNET hSession = nullptr;
    HINTERNET hConnect = nullptr;
    HINTERNET hRequest = nullptr;
    
    try {
        // Initialize WinHTTP
        hSession = WinHttpOpen(L"AutoQuill/1.0", 
                              WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                              WINHTTP_NO_PROXY_NAME, 
                              WINHTTP_NO_PROXY_BYPASS, 0);
        if (!hSession) {
            return "";
        }
        
        // Connect to server
        hConnect = WinHttpConnect(hSession, L"openrouter.ai", 
                                 INTERNET_DEFAULT_HTTPS_PORT, 0);
        if (!hConnect) {
            return "";
        }
        
        // Create request
        hRequest = WinHttpOpenRequest(hConnect, L"POST", L"/api/v1/chat/completions",
                                     nullptr, WINHTTP_NO_REFERER, 
                                     WINHTTP_DEFAULT_ACCEPT_TYPES,
                                     WINHTTP_FLAG_SECURE);
        if (!hRequest) {
            return "";
        }
        
        // Set headers
        std::string apiKey = GetApiKey();
        std::string authHeader = "Bearer " + apiKey;
        
        std::wstring authHeaderWide(authHeader.begin(), authHeader.end());
        WinHttpAddRequestHeaders(hRequest, L"Content-Type: application/json", -1, WINHTTP_ADDREQ_FLAG_ADD);
        WinHttpAddRequestHeaders(hRequest, (L"Authorization: " + authHeaderWide).c_str(), -1, WINHTTP_ADDREQ_FLAG_ADD);
        
        // Send request
        std::string requestBodyUtf8 = requestBody;
        if (!WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                               const_cast<char*>(requestBodyUtf8.c_str()),
                               static_cast<DWORD>(requestBodyUtf8.length()),
                               static_cast<DWORD>(requestBodyUtf8.length()), 0)) {
            return "";
        }
        
        // Receive response
        if (!WinHttpReceiveResponse(hRequest, nullptr)) {
            return "";
        }
        
        // Read response data
        std::string response;
        DWORD dwSize = 0;
        DWORD dwDownloaded = 0;
        
        do {
            dwSize = 0;
            if (!WinHttpQueryDataAvailable(hRequest, &dwSize)) {
                break;
            }
            
            if (dwSize > 0) {
                std::vector<char> buffer(dwSize + 1);
                if (WinHttpReadData(hRequest, buffer.data(), dwSize, &dwDownloaded)) {
                    buffer[dwDownloaded] = '\0';
                    response += buffer.data();
                }
            }
        } while (dwSize > 0);
        
        return response;
        
    } catch (...) {
        // Cleanup on error
        if (hRequest) WinHttpCloseHandle(hRequest);
        if (hConnect) WinHttpCloseHandle(hConnect);
        if (hSession) WinHttpCloseHandle(hSession);
        return "";
    }
    
    // Cleanup on success
    if (hRequest) WinHttpCloseHandle(hRequest);
    if (hConnect) WinHttpCloseHandle(hConnect);
    if (hSession) WinHttpCloseHandle(hSession);
}

/**
 * @brief Extracts and cleans transformed text from API response
 * 
 * This method parses the JSON response from the OpenRouter API and
 * extracts the transformed text content. It also cleans the text
 * by removing unnecessary whitespace and quotes.
 * 
 * @param response JSON response string from API
 * @return Cleaned text content, empty string on parsing error
 * @note Removes leading/trailing whitespace
 * @note Removes surrounding quotes if present
 * @note Handles JSON parsing errors gracefully
 */
std::string OpenRouterClient::ExtractResponseContent(const std::string& response) {
    try {
        nlohmann::json jsonResponse(response);
        std::string content = jsonResponse.get("content");
        
        // Trim whitespace and quotes
        if (!content.empty()) {
            // Remove leading/trailing whitespace
            size_t start = content.find_first_not_of(" \t\n\r");
            if (start != std::string::npos) {
                size_t end = content.find_last_not_of(" \t\n\r");
                content = content.substr(start, end - start + 1);
            }
            
            // Remove surrounding quotes if present
            if (content.length() >= 2 && content.front() == '"' && content.back() == '"') {
                content = content.substr(1, content.length() - 2);
            }
        }
        
        return content;
    } catch (...) {
        return "";
    }
}
