#pragma once

#include <filesystem>
#include <fstream>
#include <regex>
#include <stdexcept>
#include <string>

class SimpleJsonConfig {
public:
    explicit SimpleJsonConfig(const std::filesystem::path& path) {
        std::ifstream in(path);
        if (!in) {
            throw std::runtime_error("Failed to open job file: " + path.string());
        }
        text_ = {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
    }

    std::string stringValue(const std::string& key, const std::string& defaultValue = "") const {
        const std::regex pattern("\"" + key + "\"\\s*:\\s*\"([^\"]*)\"");
        std::smatch match;
        if (std::regex_search(text_, match, pattern)) {
            return match[1].str();
        }
        return defaultValue;
    }

    double numberValue(const std::string& key, double defaultValue) const {
        const std::regex pattern("\"" + key + "\"\\s*:\\s*([-+]?[0-9]*\\.?[0-9]+)");
        std::smatch match;
        if (std::regex_search(text_, match, pattern)) {
            return std::stod(match[1].str());
        }
        return defaultValue;
    }

    bool boolValue(const std::string& key, bool defaultValue) const {
        const std::regex pattern("\"" + key + "\"\\s*:\\s*(true|false)");
        std::smatch match;
        if (std::regex_search(text_, match, pattern)) {
            return match[1].str() == "true";
        }
        return defaultValue;
    }

private:
    std::string text_;
};
