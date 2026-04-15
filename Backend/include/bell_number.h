/**
 * @file bell_number.h
 * @brief Bell数计算
 */

#ifndef BELL_NUMBER_H
#define BELL_NUMBER_H

/**
 * @brief 计算 Bell 数（等价关系个数）
 * @param n 集合大小
 * @return Bell(n) 的值
 * @throws invalid_argument 如果 n 为负数
 */
long long bell(int n);

#endif // BELL_NUMBER_H
