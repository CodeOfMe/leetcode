// 375. Guess Number Higher or Lower II
#include "common.h"

// 区间 DP：dp[l][r] 表示在 [l, r] 区间内保证猜中所需的最小现金。
// 枚举本次猜测 num，最坏代价为 num + max(dp[l][num-1], dp[num+1][r])，取最小。
// 与 Python 的记忆化 dfs(1, n) 等价，这里自底向上按区间长度递推。
int getMoneyAmount(int n) {
    int dp[n + 2][n + 2];
    for (int l = 0; l <= n + 1; l++)
        for (int r = 0; r <= n + 1; r++) dp[l][r] = 0;
    for (int len = 2; len <= n; len++) {
        for (int l = 1; l + len - 1 <= n; l++) {
            int r = l + len - 1;
            int best = INT_MAX;
            // 枚举猜测值，区间与 Python 的 range(l, r) 对齐（不含 r）
            for (int num = l; num < r; num++) {
                int left = (num - 1 >= l) ? dp[l][num - 1] : 0;
                int right = (num + 1 <= r) ? dp[num + 1][r] : 0;
                int cost = num + (left > right ? left : right);
                if (cost < best) best = cost;
            }
            dp[l][r] = best;
        }
    }
    return dp[1][n];
}
