/**
 * @file file_io.h
 * @brief 文件I/O功能
 */

#ifndef FILE_IO_H
#define FILE_IO_H

#include <string>
#include <memory>
#include "equivalence_relation.h"

/**
 * @brief 从文件读取关系数据
 * @param filename 文件名
 * @return 等价关系对象智能指针，失败返回 nullptr
 */
std::unique_ptr<EquivalenceRelation> loadFromFile(const std::string& filename);

/**
 * @brief 将关系保存到文件
 * @param relation 等价关系对象
 * @param filename 文件名
 * @return 是否成功保存
 */
bool saveToFile(const EquivalenceRelation& relation, const std::string& filename);

#endif // FILE_IO_H
