/**
 * @file bell_number.cpp
 * @brief Bell数计算实现
 */

#include "bell_number.h"
#include <vector>
#include <stdexcept>
#include <limits>

using namespace std;

// Bell(25) 的精确值，用于溢出检测参考
static const long long BELL_25 = 4638590332229999353LL;
static const long long LLONG_MAX_VAL = 9223372036854775807LL;

long long bell(int n) {
    if (n < 0) {
        throw invalid_argument("Bell数的参数不能为负数");
    }
    if (n > 25) {
        throw overflow_error("Bell数计算溢出：n > 25 时超出 long long 表示范围");
    }
    if (n == 0) return 1;
    
    // 使用 Bell 三角形计算
    vector<vector<long long>> dp(n + 1, vector<long long>(n + 1, 0));
    dp[0][0] = 1;
    
    for (int i = 1; i <= n; i++) {
        dp[i][0] = dp[i - 1][i - 1];
        // 最后一行只需要 dp[n][0]，跳过不必要的计算（否则会触及 B(n+1) 溢出）
        if (i == n) break;
        for (int j = 1; j <= i; j++) {
            // 溢出检测：加法前检查
            if (dp[i][j - 1] > LLONG_MAX_VAL - dp[i - 1][j - 1]) {
                throw overflow_error("Bell数计算过程中发生溢出");
            }
            dp[i][j] = dp[i][j - 1] + dp[i - 1][j - 1];
        }
    }
    
    return dp[n][0];
}
