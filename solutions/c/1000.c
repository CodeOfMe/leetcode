// 1000. 合并 K 堆石子的最小成本 (Minimum Cost to Merge Stones)
#include "common.h"

static int K;
static int prefix[35];
static int memo[35][35];

// 区间 [i, j] 合并的最小代价
static int dp(int i, int j) {
    if (j - i + 1 < K) return 0; // 区间长度小于 K，无需合并
    if (memo[i][j] != -1) return memo[i][j];

    int res = INT_MAX;
    // 枚举分割点，步长 K-1，模拟把区间分成 K 段
    for (int mid = i; mid < j; mid += K - 1) {
        int v = dp(i, mid) + dp(mid + 1, j);
        if (v < res) res = v;
    }
    // 若当前区间可被完全合并成一堆，则加上区间总和
    if ((j - i) % (K - 1) == 0) {
        res += prefix[j + 1] - prefix[i];
    }
    memo[i][j] = res;
    return res;
}

int mergeStones(int* stones, int stonesSize, int k) {
    int n = stonesSize;
    K = k;
    if ((n - 1) % (K - 1)) return -1; // 无法合并为一堆

    for (int i = 0; i <= n; i++) prefix[i] = 0;
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + stones[i];

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            memo[i][j] = -1;

    return dp(0, n - 1);
}
