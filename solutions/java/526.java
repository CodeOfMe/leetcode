// 526. Beautiful Arrangement
import java.util.*;
class Solution {
    int nGlobal;
    int[] dp;
    int[] filled;

    // 忠实移植 Python 的带记忆化搜索。剩余数字集合等价于位掩码 mask，且 N = popcount(mask)，
    // 用 dp[mask] 记忆等价状态。
    int solve(int mask) {
        int N = 0;
        for (int b = 0; b < nGlobal; b++) if ((mask & (1 << b)) != 0) N++;
        if (N == 1) return 1;                 // 只剩一个数字，必有一种放法
        if (filled[mask] == 1) return dp[mask];
        filled[mask] = 1;
        int ans = 0;
        for (int j = 0; j < nGlobal; j++) {
            int num = j + 1;
            if ((mask & (1 << j)) == 0) continue;
            if (num % N == 0 || N % num == 0) // 与原 Python 同条件
                ans += solve(mask ^ (1 << j));
        }
        dp[mask] = ans;
        return ans;
    }

    public int countArrangement(int n) {
        nGlobal = n;
        int size = 1 << n;
        dp = new int[size];
        filled = new int[size];
        return solve(size - 1);
    }
}
