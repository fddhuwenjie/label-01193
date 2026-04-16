/**
 * @file relation_properties.h
 * @brief 关系性质检测模块，用于检测关系的自反性、对称性、传递性等性质
 */

#ifndef RELATION_PROPERTIES_H
#define RELATION_PROPERTIES_H

#include <vector>

/**
 * @brief 关系性质检测类，提供静态方法检测关系的各种性质
 */
class RelationProperties {
public:
    /**
     * @brief 检测关系是否具有自反性
     * @param matrix 关系矩阵
     * @param size 集合大小
     * @return 如果具有自反性返回true，否则返回false
     */
    static bool isReflexive(const std::vector<std::vector<bool>>& matrix, int size);

    /**
     * @brief 检测关系是否具有对称性
     * @param matrix 关系矩阵
     * @param size 集合大小
     * @return 如果具有对称性返回true，否则返回false
     */
    static bool isSymmetric(const std::vector<std::vector<bool>>& matrix, int size);

    /**
     * @brief 检测关系是否具有传递性
     * @param matrix 关系矩阵
     * @param size 集合大小
     * @return 如果具有传递性返回true，否则返回false
     */
    static bool isTransitive(const std::vector<std::vector<bool>>& matrix, int size);

    /**
     * @brief 检测关系是否为等价关系
     * @param matrix 关系矩阵
     * @param size 集合大小
     * @return 如果是等价关系返回true，否则返回false
     */
    static bool isEquivalence(const std::vector<std::vector<bool>>& matrix, int size);
};

#endif // RELATION_PROPERTIES_H
