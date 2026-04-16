/**
 * @file relation_properties.cpp
 * @brief 关系性质检测模块实现
 */

#include "relation_properties.h"
#include "logger.h"
#include <string>

using namespace std;

bool RelationProperties::isReflexive(const vector<vector<bool>>& matrix, int size) {
    for (int i = 0; i < size; i++) {
        if (!matrix[i][i]) {
            logger.debug("自反性检查失败: 缺少 (" + to_string(i) + ", " + to_string(i) + ")");
            return false;
        }
    }
    return true;
}

bool RelationProperties::isSymmetric(const vector<vector<bool>>& matrix, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (matrix[i][j] && !matrix[j][i]) {
                logger.debug("对称性检查失败: 有 (" + to_string(i) + ", " + to_string(j) + 
                            ") 但缺少 (" + to_string(j) + ", " + to_string(i) + ")");
                return false;
            }
        }
    }
    return true;
}

bool RelationProperties::isTransitive(const vector<vector<bool>>& matrix, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (!matrix[i][j]) continue;
            for (int k = 0; k < size; k++) {
                if (matrix[j][k] && !matrix[i][k]) {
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

bool RelationProperties::isEquivalence(const vector<vector<bool>>& matrix, int size) {
    return isReflexive(matrix, size) && isSymmetric(matrix, size) && isTransitive(matrix, size);
}
