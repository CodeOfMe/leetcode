// 70. Climbing Stairs
#include "common.h"

// 自顶向下记忆化搜索
static int* memo;
static int N;
static int dfs(int i) {
    if (i >= N) return i == N ? 1 : 0;
    if (memo[i] != -1) return memo[i];
    return memo[i] = dfs(i + 1) + dfs(i + 2);
}

int climbStairs(int n) {
    N = n;
    memo = (int*)malloc(sizeof(int) * (n + 1));
    for (int i = 0; i <= n; i++) memo[i] = -1;
    int ans = dfs(0);
    free(memo);
    return ans;
}
