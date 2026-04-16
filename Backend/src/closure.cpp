/**
 * @file closure.cpp
 * @brief 闭包计算模块实现
 */

#include "closure.h"
#include "logger.h"
#include <string>

using namespace std;

void Closure::makeReflexive(vector<vector<bool>>& matrix, int size) {
    for (int i = 0; i < size; i++) {
        matrix[i][i] = true;
    }
    logger.debug("已添加自反闭包");
}

void Closure::makeSymmetric(vector<vector<bool>>& matrix, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (matrix[i][j]) {
                matrix[j][i] = true;
            }
        }
    }
    logger.debug("已添加对称闭包");
}

void Closure::makeTransitive(vector<vector<bool>>& matrix, int size) {
    for (int k = 0; k < size; k++) {
        for (int i = 0; i < size; i++) {
            if (!matrix[i][k]) continue;
            for (int j = 0; j < size; j++) {
                if (matrix[k][j]) {
                    matrix[i][j] = true;
                }
            }
        }
    }
    logger.debug("已添加传递闭包（Warshall算法）");
}

void Closure::computeMinimalEquivalence(vector<vector<bool>>& matrix, int size) {
    logger.info("开始计算最小等价关系...");
    makeReflexive(matrix, size);
    makeSymmetric(matrix, size);
    makeTransitive(matrix, size);
    logger.info("最小等价关系计算完成");
}
