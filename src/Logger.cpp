#include "cvdi/Logger.hpp"

#include <chrono>
#include <iomanip>
#include <sstream>

namespace cvdi {
namespace {

const char* toString(LogLevel level) {
    switch (level) {
    case LogLevel::Info:
        return "INFO";
    case LogLevel::Warning:
        return "WARN";
    case LogLevel::Error:
        return "ERROR";
    }
    return "INFO";
}

std::string timestamp() {
    const auto now = std::chrono::system_clock::now();
    const auto time = std::chrono::system_clock::to_time_t(now);
    std::tm localTime{};
#ifdef _WIN32
    localtime_s(&localTime, &time);
#else
    localtime_r(&time, &localTime);
#endif
    std::ostringstream out;
    out << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

} // namespace

Logger::Logger(std::filesystem::path logPath) {
    if (!logPath.empty()) {
        std::filesystem::create_directories(logPath.parent_path());
        file_.open(logPath, std::ios::app);
    }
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
    const std::string line = "[" + timestamp() + "] [" + toString(level) + "] " + message;
    if (level == LogLevel::Error) {
        std::cerr << line << '\n';
    } else {
        std::cout << line << '\n';
    }
    if (file_) {
        file_ << line << '\n';
    }
}

} // namespace cvdi
