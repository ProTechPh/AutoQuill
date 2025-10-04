// This is a minimal JSON header for the project
// In a real implementation, you would download the full nlohmann/json.hpp
// For now, we'll implement a simple JSON builder for our specific use case

#pragma once
#include <string>
#include <sstream>

namespace nlohmann {
    class json {
    public:
        json() = default;
        json(const std::string& str) : data_(str) {}
        json(const char* str) : data_(str) {}
        
        static json object() { return json("{}"); }
        static json array() { return json("[]"); }
        
        json& operator[](const std::string& key) {
            // Simple implementation for our use case
            return *this;
        }
        
        json& operator[](const char* key) {
            return operator[](std::string(key));
        }
        
        std::string dump() const {
            return data_;
        }
        
        std::string get(const std::string& key) const {
            // Simple extraction for our specific response format
            if (key == "content") {
                // Extract content from choices[0].message.content
                size_t start = data_.find("\"content\":\"");
                if (start != std::string::npos) {
                    start += 11; // Length of "\"content\":\""
                    size_t end = data_.find("\"", start);
                    if (end != std::string::npos) {
                        std::string content = data_.substr(start, end - start);
                        // Unescape quotes and newlines
                        std::string result;
                        for (size_t i = 0; i < content.length(); ++i) {
                            if (content[i] == '\\' && i + 1 < content.length()) {
                                if (content[i + 1] == '"') {
                                    result += '"';
                                    ++i;
                                } else if (content[i + 1] == 'n') {
                                    result += '\n';
                                    ++i;
                                } else if (content[i + 1] == '\\') {
                                    result += '\\';
                                    ++i;
                                } else {
                                    result += content[i];
                                }
                            } else {
                                result += content[i];
                            }
                        }
                        return result;
                    }
                }
            }
            return "";
        }
        
    private:
        std::string data_;
    };
    
    // Simple JSON builder for our request
    inline std::string buildRequest(const std::string& model, const std::string& systemPrompt, const std::string& userPrompt, double temperature) {
        std::ostringstream oss;
        oss << "{\n";
        oss << "  \"model\": \"" << model << "\",\n";
        oss << "  \"messages\": [\n";
        oss << "    {\"role\": \"system\", \"content\": \"" << systemPrompt << "\"},\n";
        oss << "    {\"role\": \"user\", \"content\": \"" << userPrompt << "\"}\n";
        oss << "  ],\n";
        oss << "  \"temperature\": " << temperature << "\n";
        oss << "}";
        return oss.str();
    }
}
