/**
 * @file equivalence_relation.h
 * @brief 等价关系门面类（Facade），统一对外暴露接口
 */

#ifndef EQUIVALENCE_RELATION_H
#define EQUIVALENCE_RELATION_H

#include <vector>
#include <set>
#include <string>

/**
 * @brief 等价关系门面类，对外提供统一的等价关系操作接口
 * 
 * 该类作为门面（Facade）模式的实现，内部委托给三个独立模块：
 * - RelationProperties: 关系性质检测（自反、对称、传递性）
 * - Closure: 闭包计算（自反、对称、传递闭包）
 * - Partition: 等价类划分计算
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
     * @return 如果具有自反性返回true，否则返回false
     */
    bool isReflexive() const;

    /**
     * @brief 判断关系是否具有对称性
     * @return 如果具有对称性返回true，否则返回false
     */
    bool isSymmetric() const;

    /**
     * @brief 判断关系是否具有传递性
     * @return 如果具有传递性返回true，否则返回false
     */
    bool isTransitive() const;

    /**
     * @brief 判断关系是否为等价关系
     * @return 如果是等价关系返回true，否则返回false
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
     * @param name 关系名称，默认为 "R"
     */
    void printRelation(const std::string& name = "R") const;

    /**
     * @brief 打印关系矩阵
     */
    void printMatrix() const;

    /**
     * @brief 获取集合大小
     * @return 集合大小
     */
    int getSize() const;

    /**
     * @brief 获取关系矩阵（只读）
     * @return 关系矩阵的常量引用
     */
    const std::vector<std::vector<bool>>& getMatrix() const;
};

#endif // EQUIVALENCE_RELATION_H
