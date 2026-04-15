/**
 * @file input_validator.cpp
 * @brief 输入验证工具实现
 */

#include "input_validator.h"
#include <sstream>

using namespace std;

void InputValidator::validateSetSize(int n) {
    if (n < MIN_SET_SIZE || n > MAX_SET_SIZE) {
        ostringstream oss;
        oss << "集合大小必须在 " << MIN_SET_SIZE << " 到 " << MAX_SET_SIZE << " 之间，当前值: " << n;
        throw invalid_argument(oss.str());
    }
}

void InputValidator::validatePair(int a, int b, int n) {
    if (a < 0 || a >= n || b < 0 || b >= n) {
        ostringstream oss;
        oss << "有序对元素必须在 [0, " << (n - 1) << "] 范围内，当前: (" << a << ", " << b << ")";
        throw out_of_range(oss.str());
    }
}

void InputValidator::validatePairCount(int m, int n) {
    int maxPairs = n * n;
    if (m < 0 || m > maxPairs) {
        ostringstream oss;
        oss << "有序对数量必须在 [0, " << maxPairs << "] 范围内，当前值: " << m;
        throw invalid_argument(oss.str());
    }
}
