/**
 * @file file_io.cpp
 * @brief 文件I/O功能实现
 */

#include "file_io.h"
#include "input_validator.h"
#include "logger.h"
#include <fstream>
#include <memory>

using namespace std;

unique_ptr<EquivalenceRelation> loadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        logger.error("无法打开文件: " + filename);
        return nullptr;
    }
    
    int n, m;
    if (!(file >> n >> m)) {
        logger.error("文件格式错误: 无法读取集合大小和有序对数量");
        return nullptr;
    }
    
    try {
        InputValidator::validateSetSize(n);
        InputValidator::validatePairCount(m, n);
        
        auto relation = make_unique<EquivalenceRelation>(n);
        
        for (int i = 0; i < m; i++) {
            int a, b;
            if (!(file >> a >> b)) {
                logger.error("文件格式错误: 无法读取第 " + to_string(i + 1) + " 个有序对");
                return nullptr;
            }
            relation->addPair(a, b);
        }
        
        logger.info("成功从文件加载关系: " + filename);
        return relation;
        
    } catch (const exception& e) {
        logger.error("加载文件时出错: " + string(e.what()));
        return nullptr;
    }
}

bool saveToFile(const EquivalenceRelation& relation, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        logger.error("无法创建文件: " + filename);
        return false;
    }
    
    int n = relation.getSize();
    const auto& matrix = relation.getMatrix();
    
    // 统计有序对数量
    int pairCount = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (matrix[i][j]) pairCount++;
        }
    }
    
    // 写入集合大小和有序对数量
    file << n << " " << pairCount << endl;
    
    // 写入所有有序对
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (matrix[i][j]) {
                file << i << " " << j << endl;
            }
        }
    }
    
    logger.info("成功保存关系到文件: " + filename);
    return true;
}
