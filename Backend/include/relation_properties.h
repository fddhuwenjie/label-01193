/**
 * @file relation_properties.h
 * @brief 关系性质检测模块，提供自反性、对称性、传递性检测功能
 */

#ifndef RELATION_PROPERTIES_H
#define RELATION_PROPERTIES_H

#include <vector>

/**
 * @namespace RelationProperties
 * @brief 包含关系性质检测的相关函数
 */
namespace RelationProperties {

/**
 * @brief 判断关系是否具有自反性
 * @param matrix 关系矩阵
 * @return 如果关系是自反的返回true，否则返回false
 */
bool isReflexive(const std::vector<std::vector<bool>>& matrix);

/**
 * @brief 判断关系是否具有对称性
 * @param matrix 关系矩阵
 * @return 如果关系是对称的返回true，否则返回false
 */
bool isSymmetric(const std::vector<std::vector<bool>>& matrix);

/**
 * @brief 判断关系是否具有传递性
 * @param matrix 关系矩阵
 * @return 如果关系是传递的返回true，否则返回false
 */
bool isTransitive(const std::vector<std::vector<bool>>& matrix);

/**
 * @brief 判断关系是否为等价关系（同时满足自反性、对称性、传递性）
 * @param matrix 关系矩阵
 * @return 如果关系是等价关系返回true，否则返回false
 */
bool isEquivalence(const std::vector<std::vector<bool>>& matrix);

} // namespace RelationProperties

#endif // RELATION_PROPERTIES_H
