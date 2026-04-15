/**
 * @file cli_parser.cpp
 * @brief 命令行参数解析器实现
 */

#include "cli_parser.h"
#include <iostream>
#include <cstring>

using namespace std;

void printHelp(const string& programName) {
    cout << "用法: " << programName << " [选项]" << endl;
    cout << endl;
    cout << "等价关系判断与计算程序" << endl;
    cout << endl;
    cout << "选项:" << endl;
    cout << "  -h, --help           显示此帮助信息" << endl;
    cout << "  -f, --file <文件>    从文件中读取输入数据" << endl;
    cout << "  -o, --output <文件>  将结果输出到文件" << endl;
    cout << "  -l, --log-level <级别>" << endl;
    cout << "                       设置日志级别 (debug, info, warning, error)" << endl;
    cout << endl;
    cout << "示例:" << endl;
    cout << "  " << programName << "                    # 交互模式" << endl;
    cout << "  " << programName << " -f input.txt       # 从文件读取" << endl;
    cout << "  " << programName << " -f in.txt -o out.txt" << endl;
    cout << "  " << programName << " -l debug           # 启用调试日志" << endl;
    cout << endl;
    cout << "输入文件格式:" << endl;
    cout << "  第一行: n m  (集合大小和有序对数量)" << endl;
    cout << "  后续m行: a b (每个有序对)" << endl;
}

CliOptions parseArgs(int argc, char* argv[]) {
    CliOptions options;
    
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            options.showHelp = true;
        }
        else if (arg == "-f" || arg == "--file") {
            if (i + 1 < argc) {
                options.inputFile = argv[++i];
                options.interactive = false;
            } else {
                cerr << "错误: " << arg << " 需要一个文件路径参数" << endl;
                options.hasError = true;
            }
        }
        else if (arg == "-o" || arg == "--output") {
            if (i + 1 < argc) {
                options.outputFile = argv[++i];
            } else {
                cerr << "错误: " << arg << " 需要一个文件路径参数" << endl;
                options.hasError = true;
            }
        }
        else if (arg == "-l" || arg == "--log-level") {
            if (i + 1 < argc) {
                string level = argv[++i];
                if (level == "debug") options.logLevel = LogLevel::DEBUG;
                else if (level == "info") options.logLevel = LogLevel::INFO;
                else if (level == "warning") options.logLevel = LogLevel::WARNING;
                else if (level == "error") options.logLevel = LogLevel::ERROR;
                else {
                    cerr << "错误: 无效的日志级别 '" << level << "'，可选值: debug, info, warning, error" << endl;
                    options.hasError = true;
                }
            } else {
                cerr << "错误: " << arg << " 需要一个日志级别参数" << endl;
                options.hasError = true;
            }
        }
        else {
            cerr << "错误: 未知参数 '" << arg << "'，使用 -h 查看帮助" << endl;
            options.hasError = true;
        }
    }
    
    return options;
}
