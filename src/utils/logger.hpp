#pragma once

#include <string>
#include <vector>
#include <chrono>
#include <mutex>

namespace nexus {

enum class LogLevel {
    Debug,
    Info,
    Warning,
    Error,
    Success
};

struct LogEntry {
    LogLevel level;
    std::string message;
    std::chrono::system_clock::time_point timestamp;
};

class Logger {
public:
    static Logger& instance();

    void log(LogLevel level, const std::string& message);
    void debug(const std::string& message);
    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);
    void success(const std::string& message);

    void clear();
    [[nodiscard]] const std::vector<LogEntry>& entries() const;
    [[nodiscard]] static const char* levelToString(LogLevel level);
    [[nodiscard]] static std::string formatTimestamp(const std::chrono::system_clock::time_point& tp);

private:
    Logger() = default;
    std::vector<LogEntry> m_entries;
    mutable std::mutex m_mutex;
    static constexpr size_t MAX_ENTRIES = 1000;
};

}
