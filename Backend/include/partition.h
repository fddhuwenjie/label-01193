/**
 * @file partition.h
 * @brief 等价类划分模块，用于计算等价关系的商集（等价类划分）
 */

#ifndef PARTITION_H
#define PARTITION_H

#include <vector>
#include <set>

/**
 * @brief 等价类划分类，提供静态方法计算等价关系的商集
 */
class Partition {
public:
    /**
     * @brief 计算等价关系的等价类划分
     * @param matrix 关系矩阵（必须是等价关系矩阵）
     * @param size 集合大小
     * @return 集合 A 关于等价关系 R 的商集 A/R
     * @pre 当前关系必须是等价关系（满足自反性、对称性、传递性）
     *      调用前应先通过 RelationProperties::isEquivalence() 验证
     */
    static std::vector<std::set<int>> getPartition(const std::vector<std::vector<bool>>& matrix, int size);
};

#endif // PARTITION_H
