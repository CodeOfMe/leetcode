// 1039. Minimum Score Triangulation of Polygon
#include "common.h"

// 区间 DP，dp(i,j) 表示由顶点 i..j 组成的多边形（含边 i-j）的最小三角剖分得分。
// 枚举中间顶点 k：dp(i,j) = min(dp(i,k) + dp(k,j) + A[i]*A[j]*A[k])。
// 用二维 memo 自顶向下，对应 Python 里的 memo 字典。

static int* A_ref;
static int n_ref;
static int* memo; // n*n，初始化为 -1 表示未计算

static int dp(int i, int j) {
    if (memo[i * n_ref + j] != -1) return memo[i * n_ref + j];
    int best = INT_MAX;
    for (int k = i + 1; k < j; k++) {
        int v = dp(i, k) + dp(k, j) + A_ref[i] * A_ref[j] * A_ref[k];
        if (v < best) best = v;
    }
    if (best == INT_MAX) best = 0; // 没有可分割的 k（边），得分为 0
    memo[i * n_ref + j] = best;
    return best;
}

int minScoreTriangulation(int* A, int ASize) {
    A_ref = A;
    n_ref = ASize;
    memo = (int*)malloc(sizeof(int) * ASize * ASize);
    for (int i = 0; i < ASize * ASize; i++) memo[i] = -1;
    int ans = dp(0, ASize - 1);
    free(memo);
    return ans;
}
