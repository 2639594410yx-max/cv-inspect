#pragma once

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace cvdi {

enum class LogLevel {
    Info,
    Warning,
    Error
};

class Logger {
public:
    explicit Logger(std::filesystem::path logPath = {});

    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);

private:
    std::ofstream file_;

    void write(LogLevel level, const std::string& message);
};

} // namespace cvdi
