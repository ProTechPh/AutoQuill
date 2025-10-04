/**
 * @file OpenRouterClient.hpp
 * @brief OpenRouter API client for AI-powered text transformation
 * @author AutoQuill Team
 * @version 1.0
 * 
 * This header defines the OpenRouterClient class which handles communication
 * with the OpenRouter API for text transformation. It provides methods for
 * sending transformation requests and processing responses using the GLM-4.5-Air model.
 */

#pragma once

#include <string>
#include "HotkeyHandler.hpp"

/**
 * @class OpenRouterClient
 * @brief Handles OpenRouter API communication for text transformation
 * 
 * The OpenRouterClient class provides static methods for:
 * - Sending text transformation requests to OpenRouter API
 * - Managing API configuration (model, temperature, prompts)
 * - Handling HTTP communication with proper authentication
 * - Processing and cleaning API responses
 * 
 * This class uses the GLM-4.5-Air model through OpenRouter's API
 * and supports different transformation modes with appropriate
 * prompts and temperature settings.
 * 
 * @note All methods are static for simplicity
 * @note Uses WinHTTP for secure HTTPS communication
 * @note Requires OPENROUTER_API_KEY environment variable
 */
class OpenRouterClient {
public:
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
    static std::string TransformText(const std::string& text, TransformMode mode);
    
private:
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
    static std::string GetApiKey();
    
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
    static std::string GetModePrompt(TransformMode mode);
    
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
    static double GetModeTemperature(TransformMode mode);
    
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
    static std::string MakeHttpRequest(const std::string& requestBody);
    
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
    static std::string ExtractResponseContent(const std::string& response);
};
