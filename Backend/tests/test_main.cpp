/**
 * @file test_main.cpp
 * @brief 单元测试 — Bell 数、等价关系性质、输入验证
 *
 * 使用无外部依赖的轻量宏断言，通过 CTest 集成。
 * 构建方式：cmake .. && make && ctest --output-on-failure
 */

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <set>

#include "bell_number.h"
#include "equivalence_relation.h"
#include "input_validator.h"

using namespace std;

// ---- 简易测试框架 ------------------------------------------------
static int g_pass = 0;
static int g_fail = 0;

#define EXPECT_EQ(a, b) do { \
    auto _a = (a); auto _b = (b); \
    if (_a == _b) { ++g_pass; } \
    else { ++g_fail; \
           cerr << "FAIL " << __FILE__ << ":" << __LINE__ \
                << "  got " << _a << ", expected " << _b << "\n"; } \
} while (0)

#define EXPECT_TRUE(e) do { \
    if (e) { ++g_pass; } \
    else { ++g_fail; \
           cerr << "FAIL " << __FILE__ << ":" << __LINE__ \
                << "  expected true: " #e "\n"; } \
} while (0)

#define EXPECT_FALSE(e) EXPECT_TRUE(!(e))

#define EXPECT_THROW(expr, exc_type) do { \
    bool _threw = false; \
    try { expr; } catch (const exc_type&) { _threw = true; } catch (...) {} \
    if (_threw) { ++g_pass; } \
    else { ++g_fail; \
           cerr << "FAIL " << __FILE__ << ":" << __LINE__ \
                << "  expected exception " #exc_type " from: " #expr "\n"; } \
} while (0)

#define EXPECT_NO_THROW(expr) do { \
    bool _threw = false; \
    try { expr; } catch (...) { _threw = true; } \
    if (!_threw) { ++g_pass; } \
    else { ++g_fail; \
           cerr << "FAIL " << __FILE__ << ":" << __LINE__ \
                << "  unexpected exception from: " #expr "\n"; } \
} while (0)

// ---- Bell 数测试 ------------------------------------------------
void test_bell_known_values() {
    EXPECT_EQ(bell(0),  1LL);
    EXPECT_EQ(bell(1),  1LL);
    EXPECT_EQ(bell(2),  2LL);
    EXPECT_EQ(bell(3),  5LL);
    EXPECT_EQ(bell(4),  15LL);
    EXPECT_EQ(bell(5),  52LL);
    EXPECT_EQ(bell(10), 115975LL);
    EXPECT_EQ(bell(25), 4638590332229999353LL);
}

void test_bell_boundary_invalid() {
    EXPECT_THROW(bell(-1), invalid_argument);
    EXPECT_THROW(bell(26), overflow_error);
}

// ---- EquivalenceRelation 测试 -----------------------------------

// n=1 边界：空关系不是等价关系；加上 (0,0) 后是
void test_equivalence_n1() {
    EquivalenceRelation r(1);
    EXPECT_FALSE(r.isEquivalence());
    r.addPair(0, 0);
    EXPECT_TRUE(r.isEquivalence());
    auto p = r.getPartition();
    EXPECT_EQ((int)p.size(), 1);
}

// 空关系（n=3）：对称/传递成立，自反不满足
void test_empty_relation_properties() {
    EquivalenceRelation r(3);
    EXPECT_FALSE(r.isReflexive());
    EXPECT_TRUE(r.isSymmetric());
    EXPECT_TRUE(r.isTransitive());
    EXPECT_FALSE(r.isEquivalence());
}

// 恒等关系是最小的等价关系
void test_identity_is_equivalence() {
    EquivalenceRelation r(3);
    r.addPair(0, 0); r.addPair(1, 1); r.addPair(2, 2);
    EXPECT_TRUE(r.isEquivalence());
    auto p = r.getPartition();
    EXPECT_EQ((int)p.size(), 3);
}

// 非对称：有 (0,1) 但没有 (1,0)
void test_not_symmetric() {
    EquivalenceRelation r(3);
    r.addPair(0, 0); r.addPair(1, 1); r.addPair(2, 2);
    r.addPair(0, 1);
    EXPECT_FALSE(r.isSymmetric());
    EXPECT_FALSE(r.isEquivalence());
}

// 非传递：有 (0,1)(1,2) 但没有 (0,2)
void test_not_transitive() {
    EquivalenceRelation r(3);
    r.addPair(0, 0); r.addPair(1, 1); r.addPair(2, 2);
    r.addPair(0, 1); r.addPair(1, 0);
    r.addPair(1, 2); r.addPair(2, 1);
    EXPECT_FALSE(r.isTransitive());
    EXPECT_FALSE(r.isEquivalence());
}

// 最小等价关系：R={(0,1)} → 闭包后两个等价类 {0,1} 和 {2}
void test_minimal_equivalence_2elements() {
    EquivalenceRelation r(3);
    r.addPair(0, 1);
    r.computeMinimalEquivalence();
    EXPECT_TRUE(r.isEquivalence());
    const auto& m = r.getMatrix();
    EXPECT_TRUE(m[0][0] && m[1][1] && m[2][2]);
    EXPECT_TRUE(m[0][1] && m[1][0]);
    EXPECT_FALSE(m[0][2]);
    auto p = r.getPartition();
    EXPECT_EQ((int)p.size(), 2);
}

// 完全关系（全 1 矩阵）是等价关系，只有一个等价类
void test_full_relation_is_equivalence() {
    int n = 4;
    EquivalenceRelation r(n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            r.addPair(i, j);
    EXPECT_TRUE(r.isEquivalence());
    auto p = r.getPartition();
    EXPECT_EQ((int)p.size(), 1);
}

// 划分：{(0,0)(1,1)(2,2)(0,1)(1,0)} → {0,1} 和 {2}
void test_partition_two_classes() {
    EquivalenceRelation r(3);
    r.addPair(0, 0); r.addPair(1, 1); r.addPair(2, 2);
    r.addPair(0, 1); r.addPair(1, 0);
    EXPECT_TRUE(r.isEquivalence());
    auto p = r.getPartition();
    EXPECT_EQ((int)p.size(), 2);
}

// ---- InputValidator 测试 ----------------------------------------
void test_validate_set_size() {
    EXPECT_NO_THROW(InputValidator::validateSetSize(1));
    EXPECT_NO_THROW(InputValidator::validateSetSize(25));
    EXPECT_THROW(InputValidator::validateSetSize(0),  invalid_argument);
    EXPECT_THROW(InputValidator::validateSetSize(26), invalid_argument);
    EXPECT_THROW(InputValidator::validateSetSize(-1), invalid_argument);
}

void test_validate_pair() {
    EXPECT_NO_THROW(InputValidator::validatePair(0, 0, 3));
    EXPECT_NO_THROW(InputValidator::validatePair(2, 2, 3));
    EXPECT_THROW(InputValidator::validatePair(-1, 0, 3), out_of_range);
    EXPECT_THROW(InputValidator::validatePair(0, 3,  3), out_of_range);
}

// ---- 入口 -------------------------------------------------------
int main() {
    cout << "===== 运行单元测试 =====\n\n";

    test_bell_known_values();
    test_bell_boundary_invalid();
    test_equivalence_n1();
    test_empty_relation_properties();
    test_identity_is_equivalence();
    test_not_symmetric();
    test_not_transitive();
    test_minimal_equivalence_2elements();
    test_full_relation_is_equivalence();
    test_partition_two_classes();
    test_validate_set_size();
    test_validate_pair();

    cout << "\n结果：通过 " << g_pass << " / " << (g_pass + g_fail)
         << "  失败 " << g_fail << "\n";

    return g_fail == 0 ? 0 : 1;
}
