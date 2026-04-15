/**
 * @file equivalence_relation.cpp
 * @brief 等价关系类实现
 */

#include "equivalence_relation.h"
#include "input_validator.h"
#include "logger.h"
#include <iostream>

using namespace std;

EquivalenceRelation::EquivalenceRelation(int size) 
    : size_(size), matrix_() {
    InputValidator::validateSetSize(size);
    matrix_.assign(size, vector<bool>(size, false));
    logger.debug("创建等价关系对象，集合大小: " + to_string(size));
}

void EquivalenceRelation::addPair(int a, int b) {
    InputValidator::validatePair(a, b, size_);
    matrix_[a][b] = true;
    logger.debug("添加有序对: (" + to_string(a) + ", " + to_string(b) + ")");
}

bool EquivalenceRelation::isReflexive() const {
    for (int i = 0; i < size_; i++) {
        if (!matrix_[i][i]) {
            logger.debug("自反性检查失败: 缺少 (" + to_string(i) + ", " + to_string(i) + ")");
            return false;
        }
    }
    return true;
}

bool EquivalenceRelation::isSymmetric() const {
    for (int i = 0; i < size_; i++) {
        for (int j = 0; j < size_; j++) {
            if (matrix_[i][j] && !matrix_[j][i]) {
                logger.debug("对称性检查失败: 有 (" + to_string(i) + ", " + to_string(j) + 
                            ") 但缺少 (" + to_string(j) + ", " + to_string(i) + ")");
                return false;
            }
        }
    }
    return true;
}

bool EquivalenceRelation::isTransitive() const {
    for (int i = 0; i < size_; i++) {
        for (int j = 0; j < size_; j++) {
            if (!matrix_[i][j]) continue;
            for (int k = 0; k < size_; k++) {
                if (matrix_[j][k] && !matrix_[i][k]) {
                    logger.debug("传递性检查失败: 有 (" + to_string(i) + ", " + to_string(j) + 
                                ") 和 (" + to_string(j) + ", " + to_string(k) + 
                                ") 但缺少 (" + to_string(i) + ", " + to_string(k) + ")");
                    return false;
                }
            }
        }
    }
    return true;
}

bool EquivalenceRelation::isEquivalence() const {
    return isReflexive() && isSymmetric() && isTransitive();
}

vector<set<int>> EquivalenceRelation::getPartition() const {
    vector<bool> visited(size_, false);
    vector<set<int>> partition;
    
    for (int i = 0; i < size_; i++) {
        if (!visited[i]) {
            set<int> eqClass;
            for (int j = 0; j < size_; j++) {
                if (matrix_[i][j]) {
                    eqClass.insert(j);
                    visited[j] = true;
                }
            }
            partition.push_back(eqClass);
        }
    }
    
    logger.debug("计算等价类划分，共 " + to_string(partition.size()) + " 个等价类");
    return partition;
}

void EquivalenceRelation::makeReflexive() {
    for (int i = 0; i < size_; i++) {
        matrix_[i][i] = true;
    }
    logger.debug("已添加自反闭包");
}

void EquivalenceRelation::makeSymmetric() {
    for (int i = 0; i < size_; i++) {
        for (int j = 0; j < size_; j++) {
            if (matrix_[i][j]) {
                matrix_[j][i] = true;
            }
        }
    }
    logger.debug("已添加对称闭包");
}

void EquivalenceRelation::makeTransitive() {
    // 使用 Warshall 算法
    for (int k = 0; k < size_; k++) {
        for (int i = 0; i < size_; i++) {
            if (!matrix_[i][k]) continue;
            for (int j = 0; j < size_; j++) {
                if (matrix_[k][j]) {
                    matrix_[i][j] = true;
                }
            }
        }
    }
    logger.debug("已添加传递闭包（Warshall算法）");
}

void EquivalenceRelation::computeMinimalEquivalence() {
    logger.info("开始计算最小等价关系...");
    makeReflexive();
    makeSymmetric();
    makeTransitive();
    logger.info("最小等价关系计算完成");
}

void EquivalenceRelation::printRelation(const std::string& name) const {
    cout << name << " = {";
    bool first = true;
    for (int i = 0; i < size_; i++) {
        for (int j = 0; j < size_; j++) {
            if (matrix_[i][j]) {
                if (!first) cout << ", ";
                cout << "(" << i << "," << j << ")";
                first = false;
            }
        }
    }
    cout << "}" << endl;
}

void EquivalenceRelation::printMatrix() const {
    cout << "  ";
    for (int j = 0; j < size_; j++) cout << j << " ";
    cout << endl;
    
    for (int i = 0; i < size_; i++) {
        cout << i << " ";
        for (int j = 0; j < size_; j++) {
            cout << matrix_[i][j] << " ";
        }
        cout << endl;
    }
}

int EquivalenceRelation::getSize() const { return size_; }

const vector<vector<bool>>& EquivalenceRelation::getMatrix() const { return matrix_; }
