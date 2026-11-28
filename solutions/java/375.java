// 375. Guess Number Higher or Lower II
import java.util.*;
class Solution {
    // 区间 DP，等价于 Python 的记忆化 dfs(1, n)
    public int getMoneyAmount(int n) {
        int[][] dp = new int[n + 2][n + 2];
        for (int len = 2; len <= n; len++) {
            for (int l = 1; l + len - 1 <= n; l++) {
                int r = l + len - 1;
                int best = Integer.MAX_VALUE;
                // 枚举猜测值，区间与 Python 的 range(l, r) 对齐（不含 r）
                for (int num = l; num < r; num++) {
                    int cost = num + Math.max(dp[l][num - 1], dp[num + 1][r]);
                    best = Math.min(best, cost);
                }
                dp[l][r] = best;
            }
        }
        return dp[1][n];
    }
}
