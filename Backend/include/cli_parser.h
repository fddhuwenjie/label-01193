/**
 * @file cli_parser.h
 * @brief 命令行参数解析器
 */

#ifndef CLI_PARSER_H
#define CLI_PARSER_H

#include <string>
#include "logger.h"

/**
 * @brief 命令行参数配置结构
 */
struct CliOptions {
    bool showHelp = false;
    bool hasError = false;
    std::string inputFile;
    std::string outputFile;
    LogLevel logLevel = LogLevel::WARNING;
    bool interactive = true;  // 默认交互模式
};

/**
 * @brief 解析命令行参数
 * @param argc 参数数量
 * @param argv 参数数组
 * @return 解析后的配置
 */
CliOptions parseArgs(int argc, char* argv[]);

/**
 * @brief 打印帮助信息
 * @param programName 程序名称
 */
void printHelp(const std::string& programName);

#endif // CLI_PARSER_H
