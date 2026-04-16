/**
 * @file closure.h
 * @brief 闭包计算模块
 */

#ifndef CLOSURE_H
#define CLOSURE_H

#include <vector>

/**
 * @brief 闭包计算类，提供静态方法计算关系的自反闭包、对称闭包、传递闭包
 */
class Closure {
public:
    /**
     * @brief 计算关系的自反闭包
     * @param matrix 关系矩阵（会被修改）
     * @param size 集合大小
     */
    static void makeReflexive(std::vector<std::vector<bool>>& matrix, int size);

    /**
     * @brief 计算关系的对称闭包
     * @param matrix 关系矩阵（会被修改）
     * @param size 集合大小
     */
    static void makeSymmetric(std::vector<std::vector<bool>>& matrix, int size);

    /**
     * @brief 计算关系的传递闭包（使用 Warshall 算法）
     * @param matrix 关系矩阵（会被修改）
     * @param size 集合大小
     */
    static void makeTransitive(std::vector<std::vector<bool>>& matrix, int size);

    /**
     * @brief 计算包含当前关系的最小等价关系（自反+对称+传递闭包）
     * @param matrix 关系矩阵（会被修改）
     * @param size 集合大小
     */
    static void computeMinimalEquivalence(std::vector<std::vector<bool>>& matrix, int size);
};

#endif // CLOSURE_H
