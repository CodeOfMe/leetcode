// 1140. Stone Game II
#include "common.h"

// 从后向前累加，g_A[i] 表示从 i 开始剩余石子总数。
// dp(i,m)：当前玩家从 i 起、最多可拿 2m 堆时能拿到的最大分数。
static int* g_A;
static int** g_memo; // -1 表示未计算
static int g_N;

static int dp(int i, int m) {
    if (i + 2 * m >= g_N) return g_A[i]; // 可全拿
    if (g_memo[i][m] != -1) return g_memo[i][m];
    int best = INT_MAX; // 对手的最小得分
    for (int x = 1; x <= 2 * m; x++) {
        int v = dp(i + x, (m > x ? m : x));
        if (v < best) best = v;
    }
    g_memo[i][m] = g_A[i] - best;
    return g_memo[i][m];
}

int stoneGameII(int* A, int ASize) {
    g_N = ASize;
    g_A = (int*)malloc(sizeof(int) * g_N);
    for (int i = 0; i < g_N; i++) g_A[i] = A[i];
    g_memo = (int**)malloc(sizeof(int*) * g_N);
    for (int i = 0; i < g_N; i++) {
        g_memo[i] = (int*)malloc(sizeof(int) * g_N);
        for (int j = 0; j < g_N; j++) g_memo[i][j] = -1;
    }
    for (int i = g_N - 2; i >= 0; i--) g_A[i] += g_A[i + 1]; // 后缀和
    int res = dp(0, 1);
    for (int i = 0; i < g_N; i++) free(g_memo[i]);
    free(g_memo); free(g_A);
    return res;
}
