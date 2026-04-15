/**
 * @file input_validator.h
 * @brief 输入验证工具
 */

#ifndef INPUT_VALIDATOR_H
#define INPUT_VALIDATOR_H

#include <string>
#include <stdexcept>

/**
 * @brief 输入验证类，提供各种输入检查功能
 */
class InputValidator {
public:
    static const int MIN_SET_SIZE = 1;
    static const int MAX_SET_SIZE = 25;  // Bell(25) ≈ 4.6×10^18，接近 long long 上限
    
    /**
     * @brief 验证集合大小是否在合理范围内
     * @param n 集合大小
     * @throws invalid_argument 如果 n 不在有效范围内
     */
    static void validateSetSize(int n);
    
    /**
     * @brief 验证有序对的元素是否在集合范围内
     * @param a 第一个元素
     * @param b 第二个元素
     * @param n 集合大小
     * @throws out_of_range 如果元素超出范围
     */
    static void validatePair(int a, int b, int n);
    
    /**
     * @brief 验证有序对数量是否合理
     * @param m 有序对数量
     * @param n 集合大小
     * @throws invalid_argument 如果数量不合理
     */
    static void validatePairCount(int m, int n);
};

#endif // INPUT_VALIDATOR_H
