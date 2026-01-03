#include "logger.hpp"
#include <iomanip>
#include <sstream>

namespace nexus {

Logger& Logger::instance() {
    static Logger instance;
    return instance;
}

void Logger::log(LogLevel level, const std::string& message) {
    std::lock_guard lock(m_mutex);
    
    if (m_entries.size() >= MAX_ENTRIES) {
        m_entries.erase(m_entries.begin());
    }
    
    m_entries.push_back({
        level,
        message,
        std::chrono::system_clock::now()
    });
}

void Logger::debug(const std::string& message) { log(LogLevel::Debug, message); }
void Logger::info(const std::string& message) { log(LogLevel::Info, message); }
void Logger::warning(const std::string& message) { log(LogLevel::Warning, message); }
void Logger::error(const std::string& message) { log(LogLevel::Error, message); }
void Logger::success(const std::string& message) { log(LogLevel::Success, message); }

void Logger::clear() {
    std::lock_guard lock(m_mutex);
    m_entries.clear();
}

const std::vector<LogEntry>& Logger::entries() const {
    return m_entries;
}

const char* Logger::levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::Debug:   return "DEBUG";
        case LogLevel::Info:    return "INFO";
        case LogLevel::Warning: return "WARN";
        case LogLevel::Error:   return "ERROR";
        case LogLevel::Success: return "OK";
    }
    return "UNKNOWN";
}

std::string Logger::formatTimestamp(const std::chrono::system_clock::time_point& tp) {
    auto time = std::chrono::system_clock::to_time_t(tp);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        tp.time_since_epoch()) % 1000;
    
    std::tm tm_buf{};
    localtime_s(&tm_buf, &time);
    
    std::ostringstream oss;
    oss << std::put_time(&tm_buf, "%H:%M:%S");
    oss << '.' << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}

}
