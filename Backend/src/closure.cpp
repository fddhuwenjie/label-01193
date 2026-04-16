/**
 * @file closure.cpp
 * @brief 关系闭包计算模块实现
 */

#include "closure.h"
#include "logger.h"

using namespace std;

namespace Closure {

void makeReflexive(vector<vector<bool>>& matrix) {
    int size = matrix.size();
    for (int i = 0; i < size; i++) {
        matrix[i][i] = true;
    }
    logger.debug("已添加自反闭包");
}

void makeSymmetric(vector<vector<bool>>& matrix) {
    int size = matrix.size();
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (matrix[i][j]) {
                matrix[j][i] = true;
            }
        }
    }
    logger.debug("已添加对称闭包");
}

void makeTransitive(vector<vector<bool>>& matrix) {
    int size = matrix.size();
    // 使用 Warshall 算法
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

void computeMinimalEquivalence(vector<vector<bool>>& matrix) {
    logger.info("开始计算最小等价关系...");
    makeReflexive(matrix);
    makeSymmetric(matrix);
    makeTransitive(matrix);
    logger.info("最小等价关系计算完成");
}

} // namespace Closure
