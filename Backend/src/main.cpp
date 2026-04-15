/**
 * @file main.cpp
 * @brief 等价关系判断与计算程序 - 主程序入口
 */

#include <iostream>
#include <vector>
#include <set>
#include "logger.h"
#include "input_validator.h"
#include "input_reader.h"
#include "equivalence_relation.h"
#include "bell_number.h"
#include "file_io.h"
#include "cli_parser.h"

using namespace std;

/**
 * @brief 打印等价类划分结果
 * @param partition 划分
 * @param relName   诱导该划分的关系名，默认 "R"
 */
void printPartition(const vector<set<int>>& partition, const string& relName = "R") {
    cout << "A/" << relName << " = {";
    for (size_t i = 0; i < partition.size(); i++) {
        cout << "{";
        bool first = true;
        for (int e : partition[i]) {
            if (!first) cout << ", ";
            cout << e;
            first = false;
        }
        cout << "}";
        if (i < partition.size() - 1) cout << ", ";
    }
    cout << "}" << endl;
}

/**
 * @brief 处理等价关系分析
 */
void analyzeRelation(EquivalenceRelation& relation) {
    int n = relation.getSize();

    cout << "\n【关系 R 的表示】" << endl;
    relation.printRelation();

    cout << "\n【关系矩阵】" << endl;
    relation.printMatrix();

    cout << "\n【性质检测】" << endl;
    bool reflexive  = relation.isReflexive();
    bool symmetric  = relation.isSymmetric();
    bool transitive = relation.isTransitive();
    cout << "  自反性: " << (reflexive  ? "✓ 满足" : "✗ 不满足") << endl;
    cout << "  对称性: " << (symmetric  ? "✓ 满足" : "✗ 不满足") << endl;
    cout << "  传递性: " << (transitive ? "✓ 满足" : "✗ 不满足") << endl;

    cout << "\n【结论】" << endl;
    if (relation.isEquivalence()) {
        cout << "R 是等价关系" << endl;
        logger.info("关系R是等价关系");

        cout << "\n【等价类划分】" << endl;
        auto partition = relation.getPartition();
        printPartition(partition);
        cout << "共 " << partition.size() << " 个等价类" << endl;
    } else {
        cout << "R 不是等价关系" << endl;
        logger.info("关系R不是等价关系，计算最小等价关系");

        cout << "\n【最小等价关系】" << endl;
        relation.computeMinimalEquivalence();
        cout << "包含 R 的最小等价关系 ";
        relation.printRelation("R'");

        cout << "\n【R' 诱导的划分】" << endl;
        auto partition = relation.getPartition();
        printPartition(partition, "R'");
    }

    cout << "\n【等价关系个数】" << endl;
    cout << "集合 A 上等价关系的个数（Bell数 B_" << n << "）= "
         << bell(n) << endl;
}

/**
 * @brief 交互模式运行
 */
void runInteractive() {
    // 读取集合大小
    int n = readInt("请输入集合大小 n (1-25): ");
    InputValidator::validateSetSize(n);
    logger.info("集合大小: " + to_string(n));
    
    // 创建等价关系对象
    EquivalenceRelation relation(n);
    
    // 读取有序对数量
    int m = readInt("请输入有序对的个数: ");
    InputValidator::validatePairCount(m, n);
    logger.info("有序对数量: " + to_string(m));
    
    // 读取有序对
    if (m > 0) {
        cout << "请输入有序对 (格式: a b，每行一对):" << endl;
        for (int i = 0; i < m; i++) {
            int a, b;
            if (!readPair(a, b)) {
                throw runtime_error("读取有序对失败");
            }
            
            try {
                relation.addPair(a, b);
            } catch (const out_of_range& e) {
                logger.warning(e.what());
                cerr << "  元素超出范围 [0, " << (n - 1) << "]，请重新输入该有序对: ";
                i--;
                continue;
            }
        }
    }
    
    analyzeRelation(relation);
}

/**
 * @brief 文件模式运行
 */
void runFromFile(const string& inputFile, const string& outputFile) {
    auto relation = loadFromFile(inputFile);
    if (!relation) {
        throw runtime_error("无法从文件加载数据");
    }
    
    analyzeRelation(*relation);
    
    if (!outputFile.empty()) {
        saveToFile(*relation, outputFile);
    }
}

int main(int argc, char* argv[]) {
    // 解析命令行参数
    CliOptions options = parseArgs(argc, argv);
    
    // 显示帮助
    if (options.showHelp) {
        printHelp(argv[0]);
        return 0;
    }

    // 参数解析出错则退出
    if (options.hasError) {
        cerr << "使用 -h 或 --help 查看帮助信息" << endl;
        return 1;
    }
    
    // 设置日志级别
    logger.setLevel(options.logLevel);
    
    cout << "========================================" << endl;
    cout << "       等价关系判断与计算程序" << endl;
    cout << "========================================" << endl;
    
    try {
        if (options.interactive) {
            runInteractive();
        } else {
            runFromFile(options.inputFile, options.outputFile);
        }
        
        logger.info("程序正常结束");
        
    } catch (const invalid_argument& e) {
        logger.error("参数错误: " + string(e.what()));
        cerr << "错误: " << e.what() << endl;
        return 1;
    } catch (const out_of_range& e) {
        logger.error("范围错误: " + string(e.what()));
        cerr << "错误: " << e.what() << endl;
        return 1;
    } catch (const runtime_error& e) {
        logger.error("运行时错误: " + string(e.what()));
        cerr << "错误: " << e.what() << endl;
        return 1;
    } catch (const exception& e) {
        logger.error("未知错误: " + string(e.what()));
        cerr << "发生未知错误: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
