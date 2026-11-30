// 329. 矩阵中的最长递增路径
#include "common.h"

// 全局暂存，避免在递归签名里层层传递
static int** g_mat;
static int** g_dp;
static int g_m, g_n;

// 深度优先搜索：计算从 (i,j) 出发的最长递增路径长度
static int dfs(int i, int j) {
    if (g_dp[i][j] == 0) {
        int best = 1;
        const int dx[4] = {-1, 1, 0, 0};
        const int dy[4] = {0, 0, -1, 1};
        for (int k = 0; k < 4; k++) {
            int x = i + dx[k], y = j + dy[k];
            if (x >= 0 && x < g_m && y >= 0 && y < g_n
                && g_mat[x][y] > g_mat[i][j]) {
                int cand = 1 + dfs(x, y);
                if (cand > best) best = cand;
            }
        }
        g_dp[i][j] = best;
    }
    return g_dp[i][j];
}

int longestIncreasingPath(int** matrix, int matrixSize, int* matrixColSize) {
    if (matrixSize == 0) return 0;
    g_mat = matrix;
    g_m = matrixSize;
    g_n = matrixColSize[0];

    // dp 数组，记录每个位置的最长递增路径长度，0 表示未计算
    g_dp = (int**)malloc(sizeof(int*) * g_m);
    for (int i = 0; i < g_m; i++) {
        g_dp[i] = (int*)calloc(g_n, sizeof(int));
    }

    int res = 0;
    for (int i = 0; i < g_m; i++)
        for (int j = 0; j < g_n; j++) {
            int v = dfs(i, j);
            if (v > res) res = v;
        }

    for (int i = 0; i < g_m; i++) free(g_dp[i]);
    free(g_dp);
    return res;
}
