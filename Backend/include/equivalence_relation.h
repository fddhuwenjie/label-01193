/**
 * @file equivalence_relation.h
 * @brief 等价关系类（门面模式）
 */

#ifndef EQUIVALENCE_RELATION_H
#define EQUIVALENCE_RELATION_H

#include <vector>
#include <set>
#include <string>

#include "relation_properties.h"
#include "closure.h"
#include "partition.h"

/**
 * @brief 等价关系类，作为门面统一对外暴露接口
 * 
 * 内部委托给三个独立模块：
 * - RelationProperties: 性质检测（自反/对称/传递性）
 * - Closure: 闭包计算（自反闭包/对称闭包/传递闭包）
 * - Partition: 等价类划分
 */
class EquivalenceRelation {
private:
    int size_;                              // 集合大小
    std::vector<std::vector<bool>> matrix_; // 关系矩阵

public:
    /**
     * @brief 构造函数
     * @param size 集合大小
     * @throws invalid_argument 如果 size 不在有效范围内
     */
    explicit EquivalenceRelation(int size);

    /**
     * @brief 添加有序对到关系中
     * @param a 第一个元素
     * @param b 第二个元素
     * @throws out_of_range 如果元素超出范围
     */
    void addPair(int a, int b);

    /**
     * @brief 判断关系是否具有自反性
     */
    bool isReflexive() const;

    /**
     * @brief 判断关系是否具有对称性
     */
    bool isSymmetric() const;

    /**
     * @brief 判断关系是否具有传递性
     */
    bool isTransitive() const;

    /**
     * @brief 判断关系是否为等价关系
     */
    bool isEquivalence() const;

    /**
     * @brief 获取等价类划分
     * @pre 当前关系必须是等价关系（满足自反性、对称性、传递性）
     *      调用前应先通过 isEquivalence() 验证，或调用 computeMinimalEquivalence()
     * @return 集合 A 关于等价关系 R 的商集 A/R
     */
    std::vector<std::set<int>> getPartition() const;

    /**
     * @brief 使关系具有自反性（自反闭包）
     */
    void makeReflexive();

    /**
     * @brief 使关系具有对称性（对称闭包）
     */
    void makeSymmetric();

    /**
     * @brief 使关系具有传递性（传递闭包）
     */
    void makeTransitive();

    /**
     * @brief 计算包含当前关系的最小等价关系
     */
    void computeMinimalEquivalence();

    /**
     * @brief 打印关系的有序对表示
     */
    void printRelation(const std::string& name = "R") const;

    /**
     * @brief 打印关系矩阵
     */
    void printMatrix() const;

    /**
     * @brief 获取集合大小
     */
    int getSize() const;

    /**
     * @brief 获取关系矩阵（只读）
     */
    const std::vector<std::vector<bool>>& getMatrix() const;
};

#endif // EQUIVALENCE_RELATION_H
