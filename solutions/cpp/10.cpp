// 10. Regular Expression Matching
#include "common.h"
class Solution {
public:
    // 用 2D DP 实现 '.' 与 '*' 全串匹配（dp[i][j]: s 前 i 个能否被 p 前 j 个匹配）
    bool isMatch(string s, string p) {
        int n = s.size(), m = p.size();
        vector<vector<bool>> dp(n + 1, vector<bool>(m + 1, false));
        auto matchChar = [](char sc, char pc) { return pc == '.' || sc == pc; };
        dp[0][0] = true;
        for (int j = 2; j <= m; j++)
            if (p[j - 1] == '*') dp[0][j] = dp[0][j - 2];
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (p[j - 1] == '*') {
                    dp[i][j] = dp[i][j - 2];  // '*' 匹配零个
                    if (matchChar(s[i - 1], p[j - 2])) dp[i][j] = dp[i][j] || dp[i - 1][j];
                } else if (matchChar(s[i - 1], p[j - 1])) {
                    dp[i][j] = dp[i - 1][j - 1];
                }
            }
        }
        return dp[n][m];
    }
};
