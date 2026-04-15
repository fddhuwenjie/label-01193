/**
 * @file input_reader.h
 * @brief 输入读取工具
 */

#ifndef INPUT_READER_H
#define INPUT_READER_H

#include <string>

/**
 * @brief 安全读取整数，带重试机制
 * @param prompt 提示信息
 * @param maxRetries 最大重试次数
 * @return 读取的整数
 * @throws runtime_error 如果超过最大重试次数
 */
int readInt(const std::string& prompt, int maxRetries = 3);

/**
 * @brief 安全读取有序对
 * @param a 输出参数，第一个元素
 * @param b 输出参数，第二个元素
 * @param maxRetries 最大重试次数
 * @return 是否成功读取
 */
bool readPair(int& a, int& b, int maxRetries = 3);

#endif // INPUT_READER_H
