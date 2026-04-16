/**
 * @file partition.cpp
 * @brief 等价类划分模块实现
 */

#include "partition.h"
#include "logger.h"
#include <vector>
#include <set>
#include <string>

using namespace std;

namespace Partition {

vector<set<int>> getPartition(const vector<vector<bool>>& matrix) {
    int size = matrix.size();
    vector<bool> visited(size, false);
    vector<set<int>> partition;
    
    for (int i = 0; i < size; i++) {
        if (!visited[i]) {
            set<int> eqClass;
            for (int j = 0; j < size; j++) {
                if (matrix[i][j]) {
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

} // namespace Partition
