// 375. Guess Number Higher or Lower II
#include "common.h"
class Solution {
public:
    // 区间 DP，等价于 Python 的记忆化 dfs(1, n)
    int getMoneyAmount(int n) {
        vector<vector<int>> dp(n + 2, vector<int>(n + 2, 0));
        for (int len = 2; len <= n; len++) {
            for (int l = 1; l + len - 1 <= n; l++) {
                int r = l + len - 1;
                int best = INT_MAX;
                // 枚举猜测值，区间与 Python 的 range(l, r) 对齐（不含 r）
                for (int num = l; num < r; num++) {
                    int cost = num + max(dp[l][num - 1], dp[num + 1][r]);
                    best = min(best, cost);
                }
                dp[l][r] = best;
            }
        }
        return dp[1][n];
    }
};
