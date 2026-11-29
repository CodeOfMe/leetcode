// 741. Cherry Pickup
#include "common.h"

// 两个机器人从 (0,0) 同时走到 (n-1,n-1)，每步各自向右或向下。
// 用四维记忆化 dp(i1,j1,i2,j2) 还原 Python 的递归搜索。
static int GN;
static int **GG;
static int *memo; // 8^4 大小，INT_MIN 表示未计算

static int dp(int i1, int j1, int i2, int j2) {
    // 越界或遇到 -1：不可达
    if (i1 == GN || j1 == GN || i2 == GN || j2 == GN) return -1;
    if (GG[i1][j1] == -1 || GG[i2][j2] == -1) return -1;

    int idx = ((i1 * 8 + j1) * 8 + i2) * 8 + j2;
    if (memo[idx] != INT_MIN) return memo[idx];

    // 两个机器人同时到达终点
    if (i1 == GN - 1 && i2 == GN - 1 && j1 == GN - 1 && j2 == GN - 1)
        return GG[GN - 1][GN - 1];

    // 四种移动方式取最大
    int mx = dp(i1 + 1, j1, i2 + 1, j2);
    int a = dp(i1 + 1, j1, i2, j2 + 1); if (a > mx) mx = a;
    int b = dp(i1, j1 + 1, i2 + 1, j2); if (b > mx) mx = b;
    int c = dp(i1, j1 + 1, i2, j2 + 1); if (c > mx) mx = c;

    int out;
    if (mx == -1) out = -1;
    else if (i1 == i2 && j1 == j2) out = mx + GG[i1][j1];          // 同一格只算一次
    else out = mx + GG[i1][j1] + GG[i2][j2];

    memo[idx] = out;
    return out;
}

int cherryPickup(int** grid, int gridSize, int* gridColSize) {
    (void)gridColSize;
    if (grid[gridSize - 1][gridSize - 1] == -1) return 0;
    GN = gridSize; GG = grid;
    memo = (int*)malloc(sizeof(int) * 8 * 8 * 8 * 8);
    for (int i = 0; i < 8 * 8 * 8 * 8; i++) memo[i] = INT_MIN;
    int ans = dp(0, 0, 0, 0);
    free(memo);
    return ans > 0 ? ans : 0;
}
