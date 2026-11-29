// 813. Largest Sum of Averages
#include "common.h"

// 记忆化搜索：search(n, k) 表示把前 n 个数分成 k 组的最大平均分之和
static double memo[101][101];
static int seen[101][101];
static int *gA;

static double search(int n, int k) {
    if (n < k) return 0.0;
    if (seen[n][k]) return memo[n][k];
    seen[n][k] = 1;
    if (k == 1) {
        double s = 0.0;
        for (int i = 0; i < n; i++) s += gA[i];
        memo[n][k] = s / (double)n;
        return memo[n][k];
    }
    double cur = 0.0, best = 0.0;
    for (int i = n - 1; i >= 1; i--) {
        cur += gA[i];
        double cand = search(i, k - 1) + cur / (double)(n - i);
        if (cand > best) best = cand;
    }
    memo[n][k] = best;
    return best;
}

double largestSumOfAverages(int* A, int ASize, int K) {
    gA = A;
    for (int i = 0; i <= ASize; i++)
        for (int j = 0; j <= K; j++) seen[i][j] = 0;
    return search(ASize, K);
}
