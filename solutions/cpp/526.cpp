// 526. Beautiful Arrangement
#include "common.h"
class Solution {
public:
    // 忠实移植 Python 的带记忆化搜索。Python 用 (N, arr) 做 memo，arr 是剩余数字集合，
    // N = len(arr)。剩余集合等价于位掩码 mask，且 N = popcount(mask)，故用 dp[mask] 记忆。
    int n_global;
    vector<int> dp;
    vector<int> filled;

    int solve(int mask) {
        int N = 0;
        for (int b = 0; b < n_global; b++) if (mask & (1 << b)) N++;
        if (N == 1) return 1;                 // 只剩一个数字，必有一种放法
        if (filled[mask]) return dp[mask];
        filled[mask] = 1;
        int ans = 0;
        for (int j = 0; j < n_global; j++) {
            int num = j + 1;                  // arr[j] 的取值
            if (!(mask & (1 << j))) continue;
            if (num % N == 0 || N % num == 0) // 与原 Python 同条件
                ans += solve(mask ^ (1 << j));
        }
        dp[mask] = ans;
        return ans;
    }

    int countArrangement(int n) {
        n_global = n;
        int size = 1 << n;
        dp.assign(size, 0);
        filled.assign(size, 0);
        return solve(size - 1);
    }
};
