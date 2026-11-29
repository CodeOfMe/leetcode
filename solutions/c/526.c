// 526. Beautiful Arrangement
#include "common.h"

// 忠实移植 Python 的带记忆化搜索。Python 用 (N, arr) 做 memo，arr 是剩余数字集合，
// 且 N = len(arr)。由于剩余数字集合完全等价于一个位掩码 mask，且 N = popcount(mask)，
// 这里用 dp[mask] 等价地记忆同一状态：当前要填的位置（值域上界）为 N = popcount(mask)。
static int n_global;
static int* dp;        // memo，大小 1<<n
static int* filled;    // 标记该 mask 是否已计算

// 计算剩余数字集合为 mask 时的合法排列数
static int solve(int mask) {
    int N = 0;
    for (int b = 0; b < n_global; b++) if (mask & (1 << b)) N++;
    if (N == 1) return 1;              // 只剩一个数字，必有一种放法
    if (filled[mask]) return dp[mask];
    filled[mask] = 1;
    int ans = 0;
    for (int j = 0; j < n_global; j++) {
        int num = j + 1;               // arr[j] 的取值（1..N 的数字）
        if (!(mask & (1 << j))) continue;
        // 与原 Python 同条件：num 能放在第 N 个位置
        if (num % N == 0 || N % num == 0) {
            ans += solve(mask ^ (1 << j));
        }
    }
    dp[mask] = ans;
    return ans;
}

int countArrangement(int n) {
    n_global = n;
    int size = 1 << n;
    dp = (int*)calloc(size, sizeof(int));
    filled = (int*)calloc(size, sizeof(int));
    int res = solve(size - 1);         // 初始集合为 1..n 全部数字
    free(dp); free(filled);
    return res;
}
