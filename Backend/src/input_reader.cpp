/**
 * @file input_reader.cpp
 * @brief 输入读取工具实现
 */

#include "input_reader.h"
#include "logger.h"
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace std;

int readInt(const string& prompt, int maxRetries) {
    int value;
    int retries = 0;
    
    while (retries < maxRetries) {
        cout << prompt;
        if (cin >> value) {
            return value;
        }
        
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        retries++;
        logger.warning("输入无效，请输入整数。剩余尝试次数: " + to_string(maxRetries - retries));
    }
    
    throw runtime_error("输入错误次数过多，程序终止");
}

bool readPair(int& a, int& b, int maxRetries) {
    int retries = 0;
    
    while (retries < maxRetries) {
        if (cin >> a >> b) {
            return true;
        }
        
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        retries++;
        logger.warning("有序对格式错误，请输入两个整数。剩余尝试次数: " + to_string(maxRetries - retries));
    }
    
    return false;
}
