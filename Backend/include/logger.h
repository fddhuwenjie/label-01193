/**
 * @file logger.h
 * @brief 日志系统
 */

#ifndef LOGGER_H
#define LOGGER_H

#include <iostream>
#include <string>
#include <ctime>

/**
 * @brief 日志级别枚举
 */
enum class LogLevel { DEBUG, INFO, WARNING, ERROR };

/**
 * @brief 简单的日志类，支持多级别日志输出
 */
class Logger {
private:
    LogLevel minLevel_;
    std::ostream& output_;
    
    std::string getLevelString(LogLevel level) const;
    std::string getTimestamp() const;

public:
    explicit Logger(LogLevel minLevel = LogLevel::INFO, std::ostream& out = std::cout);
    
    void log(LogLevel level, const std::string& message);
    void debug(const std::string& msg);
    void info(const std::string& msg);
    void warning(const std::string& msg);
    void error(const std::string& msg);
    void setLevel(LogLevel level);
};

// 全局日志实例声明
extern Logger logger;

#endif // LOGGER_H
