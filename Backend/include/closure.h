/**
 * @file closure.h
 * @brief 关系闭包计算模块，提供自反闭包、对称闭包、传递闭包计算功能
 */

#ifndef CLOSURE_H
#define CLOSURE_H

#include <vector>

/**
 * @namespace Closure
 * @brief 包含关系闭包计算的相关函数
 */
namespace Closure {

/**
 * @brief 计算关系的自反闭包（直接修改原矩阵）
 * @param matrix 关系矩阵
 */
void makeReflexive(std::vector<std::vector<bool>>& matrix);

/**
 * @brief 计算关系的对称闭包（直接修改原矩阵）
 * @param matrix 关系矩阵
 */
void makeSymmetric(std::vector<std::vector<bool>>& matrix);

/**
 * @brief 计算关系的传递闭包（直接修改原矩阵，使用Warshall算法）
 * @param matrix 关系矩阵
 */
void makeTransitive(std::vector<std::vector<bool>>& matrix);

/**
 * @brief 计算包含当前关系的最小等价关系（依次计算自反、对称、传递闭包）
 * @param matrix 关系矩阵
 */
void computeMinimalEquivalence(std::vector<std::vector<bool>>& matrix);

} // namespace Closure

#endif // CLOSURE_H
