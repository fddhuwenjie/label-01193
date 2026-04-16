/**
 * @file partition.h
 * @brief 等价类划分模块，提供等价关系的等价类计算功能
 */

#ifndef PARTITION_H
#define PARTITION_H

#include <vector>
#include <set>

/**
 * @namespace Partition
 * @brief 包含等价类划分计算的相关函数
 */
namespace Partition {

/**
 * @brief 计算等价关系的等价类划分
 * @pre 输入的关系矩阵必须是等价关系（满足自反性、对称性、传递性）
 * @param matrix 等价关系矩阵
 * @return 集合关于等价关系的商集（等价类集合）
 */
std::vector<std::set<int>> getPartition(const std::vector<std::vector<bool>>& matrix);

} // namespace Partition

#endif // PARTITION_H
