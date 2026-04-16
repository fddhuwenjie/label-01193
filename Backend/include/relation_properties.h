/**
 * @file relation_properties.h
 * @brief 关系性质检测模块
 */

#ifndef RELATION_PROPERTIES_H
#define RELATION_PROPERTIES_H

#include <vector>

/**
 * @brief 关系性质检测类，提供静态方法检测关系的自反性、对称性、传递性
 */
class RelationProperties {
public:
    /**
     * @brief 判断关系是否具有自反性
     * @param matrix 关系矩阵
     * @param size 集合大小
     * @return true 如果具有自反性，false 否则
     */
    static bool isReflexive(const std::vector<std::vector<bool>>& matrix, int size);

    /**
     * @brief 判断关系是否具有对称性
     * @param matrix 关系矩阵
     * @param size 集合大小
     * @return true 如果具有对称性，false 否则
     */
    static bool isSymmetric(const std::vector<std::vector<bool>>& matrix, int size);

    /**
     * @brief 判断关系是否具有传递性
     * @param matrix 关系矩阵
     * @param size 集合大小
     * @return true 如果具有传递性，false 否则
     */
    static bool isTransitive(const std::vector<std::vector<bool>>& matrix, int size);

    /**
     * @brief 判断关系是否为等价关系
     * @param matrix 关系矩阵
     * @param size 集合大小
     * @return true 如果是等价关系，false 否则
     */
    static bool isEquivalence(const std::vector<std::vector<bool>>& matrix, int size);
};

#endif // RELATION_PROPERTIES_H
