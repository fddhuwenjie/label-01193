/**
 * @file equivalence_relation.cpp
 * @brief 等价关系门面类实现（Facade）
 */

#include "equivalence_relation.h"
#include "relation_properties.h"
#include "closure.h"
#include "partition.h"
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
    return RelationProperties::isReflexive(matrix_, size_);
}

bool EquivalenceRelation::isSymmetric() const {
    return RelationProperties::isSymmetric(matrix_, size_);
}

bool EquivalenceRelation::isTransitive() const {
    return RelationProperties::isTransitive(matrix_, size_);
}

bool EquivalenceRelation::isEquivalence() const {
    return RelationProperties::isEquivalence(matrix_, size_);
}

vector<set<int>> EquivalenceRelation::getPartition() const {
    return Partition::getPartition(matrix_, size_);
}

void EquivalenceRelation::makeReflexive() {
    Closure::makeReflexive(matrix_, size_);
}

void EquivalenceRelation::makeSymmetric() {
    Closure::makeSymmetric(matrix_, size_);
}

void EquivalenceRelation::makeTransitive() {
    Closure::makeTransitive(matrix_, size_);
}

void EquivalenceRelation::computeMinimalEquivalence() {
    Closure::computeMinimalEquivalence(matrix_, size_);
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
