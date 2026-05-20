#pragma once

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>

namespace cvdi {

enum class LogLevel {
    Debug,
    Info,
    Warning,
    Error
};

struct LoggerOptions {
    std::filesystem::path logPath;
    std::string component = "app";
    LogLevel minLevel = LogLevel::Info;
    std::uintmax_t maxFileBytes = 1024 * 1024;
    bool consoleEnabled = true;
    bool flushEachLine = true;
};

class Logger {
public:
    explicit Logger(std::filesystem::path logPath = {});
    explicit Logger(LoggerOptions options);

    void debug(const std::string& message);
    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);

private:
    LoggerOptions options_;
    std::ofstream file_;
    std::mutex mutex_;

    void write(LogLevel level, const std::string& message);
    void openFile();
    void rotateIfNeeded();
};

} // namespace cvdi
