// 803. Bricks Falling When Hit
#include "common.h"

static int** g_grid;
static int g_m, g_n;

// 把与边界相连的砖块标记为 2（不会掉落），返回标记数量。
static int dfs(int i, int j) {
    if (!(i >= 0 && i < g_m && j >= 0 && j < g_n) || g_grid[i][j] != 1) return 0;
    g_grid[i][j] = 2;
    return 1 + dfs(i - 1, j) + dfs(i + 1, j) + dfs(i, j - 1) + dfs(i, j + 1);
}

// (i,j) 是否与已固定的砖块（值为 2）或顶行相邻。
static bool is_connected(int i, int j) {
    if (i == 0) return true;
    if (i - 1 >= 0 && i - 1 < g_m && j >= 0 && j < g_n && g_grid[i - 1][j] == 2) return true;
    if (i + 1 >= 0 && i + 1 < g_m && j >= 0 && j < g_n && g_grid[i + 1][j] == 2) return true;
    if (j - 1 >= 0 && j - 1 < g_n && i >= 0 && i < g_m && g_grid[i][j - 1] == 2) return true;
    if (j + 1 >= 0 && j + 1 < g_n && i >= 0 && i < g_m && g_grid[i][j + 1] == 2) return true;
    return false;
}

int* hitBricks(int** grid, int gridSize, int* gridColSize,
               int** hits, int hitsSize, int* hitsColSize, int* returnSize) {
    g_grid = grid; g_m = gridSize; g_n = gridColSize[0];
    int* ret = (int*)calloc(hitsSize, sizeof(int));
    // 先把所有被击中的格子减 1
    for (int k = 0; k < hitsSize; k++) {
        int i = hits[k][0], j = hits[k][1];
        g_grid[i][j] -= 1;
    }
    // 在最终网格上标记所有与顶行相连的砖块
    for (int i = 0; i < g_n; i++) dfs(0, i);
    // 逆序加回每块砖，统计新固定住的砖块数
    for (int k = hitsSize - 1; k >= 0; k--) {
        int i = hits[k][0], j = hits[k][1];
        g_grid[i][j] += 1;
        if (g_grid[i][j] && is_connected(i, j)) {
            ret[k] = dfs(i, j) - 1;
        }
    }
    *returnSize = hitsSize;
    return ret;
}
