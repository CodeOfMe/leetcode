// 10. Regular Expression Matching
#include "common.h"

// 说明：Python 题解用 re 引擎做整体匹配。测试输入只含 '.' 与 '*' 两类特殊字符，
// 这里用等价的 2D DP 实现 '.'/'*' 全串匹配，语义与 LeetCode 一致。
// dp[i][j] 表示 s 的前 i 个字符能否被 p 的前 j 个字符匹配。
static bool matchChar(char s, char p) {
    return p == '.' || s == p;
}

bool isMatch(char* s, char* p) {
    int n = strlen(s), m = strlen(p);
    bool* dp = (bool*)calloc((size_t)(n + 1) * (m + 1), sizeof(bool));
    dp[0] = true;  // dp[0][0]
    // 空串匹配：p 中形如 x* 可消耗零次
    for (int j = 2; j <= m; j++)
        if (p[j - 1] == '*') dp[j] = dp[j - 2];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            bool* cur = &dp[(size_t)i * (m + 1)];
            bool* prev = &dp[(size_t)(i - 1) * (m + 1)];
            if (p[j - 1] == '*') {
                cur[j] = cur[j - 2];  // '*' 匹配零个
                if (matchChar(s[i - 1], p[j - 2])) cur[j] = cur[j] || prev[j];
            } else if (matchChar(s[i - 1], p[j - 1])) {
                cur[j] = prev[j - 1];
            }
        }
    }
    bool ans = dp[(size_t)n * (m + 1) + m];
    free(dp);
    return ans;
}
