#include "cvdi/Logger.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <utility>

namespace cvdi {
namespace {

const char* toString(LogLevel level) {
    switch (level) {
    case LogLevel::Debug:
        return "DEBUG";
    case LogLevel::Info:
        return "INFO";
    case LogLevel::Warning:
        return "WARN";
    case LogLevel::Error:
        return "ERROR";
    }
    return "INFO";
}

bool shouldWrite(LogLevel level, LogLevel minLevel) {
    return static_cast<int>(level) >= static_cast<int>(minLevel);
}

std::string timestamp() {
    const auto now = std::chrono::system_clock::now();
    const auto time = std::chrono::system_clock::to_time_t(now);
    const auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(
                                  now.time_since_epoch()) %
                              1000;
    std::tm localTime{};
#ifdef _WIN32
    localtime_s(&localTime, &time);
#else
    localtime_r(&time, &localTime);
#endif
    std::ostringstream out;
    out << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S") << '.'
        << std::setw(3) << std::setfill('0') << milliseconds.count();
    return out.str();
}

} // namespace

Logger::Logger(std::filesystem::path logPath)
    : Logger(LoggerOptions{std::move(logPath)}) {
}

Logger::Logger(LoggerOptions options)
    : options_(std::move(options)) {
    openFile();
}

void Logger::debug(const std::string& message) {
    write(LogLevel::Debug, message);
}

void Logger::info(const std::string& message) {
    write(LogLevel::Info, message);
}

void Logger::warning(const std::string& message) {
    write(LogLevel::Warning, message);
}

void Logger::error(const std::string& message) {
    write(LogLevel::Error, message);
}

void Logger::write(LogLevel level, const std::string& message) {
    if (!shouldWrite(level, options_.minLevel)) {
        return;
    }

    std::lock_guard<std::mutex> lock(mutex_);
    rotateIfNeeded();

    const std::string line = "[" + timestamp() + "] [" + toString(level) + "] [" +
                             options_.component + "] " + message;
    if (options_.consoleEnabled) {
        if (level == LogLevel::Error) {
            std::cerr << line << '\n';
        } else {
            std::cout << line << '\n';
        }
    }
    if (file_) {
        file_ << line << '\n';
        if (options_.flushEachLine) {
            file_.flush();
        }
    }
}

void Logger::openFile() {
    if (options_.logPath.empty()) {
        return;
    }
    const auto parent = options_.logPath.parent_path();
    if (!parent.empty()) {
        std::filesystem::create_directories(parent);
    }
    file_.open(options_.logPath, std::ios::app);
}

void Logger::rotateIfNeeded() {
    if (options_.logPath.empty() || options_.maxFileBytes == 0) {
        return;
    }
    std::error_code ec;
    if (!std::filesystem::exists(options_.logPath, ec) ||
        std::filesystem::file_size(options_.logPath, ec) < options_.maxFileBytes) {
        return;
    }

    if (file_) {
        file_.close();
    }
    const auto rotatedPath = options_.logPath.string() + ".1";
    std::filesystem::remove(rotatedPath, ec);
    std::filesystem::rename(options_.logPath, rotatedPath, ec);
    openFile();
}

} // namespace cvdi
