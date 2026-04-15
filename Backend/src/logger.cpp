/**
 * @file logger.cpp
 * @brief 日志系统实现
 */

#include "logger.h"

using namespace std;

// 全局日志实例：默认级别 WARNING，输出到 stderr 避免污染正文
Logger logger(LogLevel::WARNING, std::cerr);

string Logger::getLevelString(LogLevel level) const {
    switch (level) {
        case LogLevel::DEBUG:   return "[DEBUG]";
        case LogLevel::INFO:    return "[INFO]";
        case LogLevel::WARNING: return "[WARN]";
        case LogLevel::ERROR:   return "[ERROR]";
        default:                return "[UNKNOWN]";
    }
}

string Logger::getTimestamp() const {
    time_t now = time(nullptr);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buf);
}

Logger::Logger(LogLevel minLevel, ostream& out)
    : minLevel_(minLevel), output_(out) {}

void Logger::log(LogLevel level, const string& message) {
    if (level >= minLevel_) {
        output_ << getTimestamp() << " " << getLevelString(level) << " " << message << endl;
    }
}

void Logger::debug(const string& msg)   { log(LogLevel::DEBUG, msg); }
void Logger::info(const string& msg)    { log(LogLevel::INFO, msg); }
void Logger::warning(const string& msg) { log(LogLevel::WARNING, msg); }
void Logger::error(const string& msg)   { log(LogLevel::ERROR, msg); }
void Logger::setLevel(LogLevel level)   { minLevel_ = level; }
