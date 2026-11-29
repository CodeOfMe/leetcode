// 576. Out of Boundary Paths
#include "common.h"

static const long long MOD = 1000000007LL;

// 在给定步数内从 (i,j) 出发到达边界的方案数（记忆化搜索）
static long long dfs(int m, int n, int i, int j, int k, int* memo, int stride) {
    int out = (i < 0 || j < 0 || i >= m || j >= n);
    if (k >= 0 && out) return 1;  // 越界且步数未用尽，记一次成功
    if (k < 0) return 0;          // 步数用尽仍未越界

    long long idx = ((long long)i * n + j) * stride + k;
    if (memo[idx] != -1) return memo[idx];

    long long res = 0;
    res += dfs(m, n, i + 1, j, k - 1, memo, stride);
    res += dfs(m, n, i - 1, j, k - 1, memo, stride);
    res += dfs(m, n, i, j + 1, k - 1, memo, stride);
    res += dfs(m, n, i, j - 1, k - 1, memo, stride);
    res %= MOD;
    memo[idx] = (int)res;
    return res;
}

int findPaths(int m, int n, int N, int i, int j) {
    int stride = N + 1;
    long long total = (long long)m * n * stride;
    int* memo = (int*)malloc(sizeof(int) * (size_t)total);
    for (long long t = 0; t < total; t++) memo[t] = -1;
    long long ans = dfs(m, n, i, j, N, memo, stride);
    free(memo);
    return (int)ans;
}
