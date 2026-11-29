// 583. Delete Operation for Two Strings
#include "common.h"

class Solution {
public:
    // 计算两个字符串的最小编辑距离（只统计插入/删除）
    int minDistance(string w1, string w2) {
        int m = (int)w1.size(), n = (int)w2.size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

        for (int i = 0; i <= m; i++) {
            for (int j = 0; j <= n; j++) {
                if (i == 0 || j == 0) {
                    dp[i][j] = i + j;
                } else if (w1[i - 1] == w2[j - 1]) {
                    // 如果字符相同，不需要编辑操作
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    // 计算插入或删除的最小编辑距离
                    dp[i][j] = min(dp[i][j - 1] + 1, dp[i - 1][j] + 1);
                }
            }
        }
        return dp[m][n];
    }
};
