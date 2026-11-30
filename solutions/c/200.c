// 200. Number of Islands
#include "common.h"

static int g_n, g_m;

// 使用深度优先搜索探索岛屿：把访问过的 "1" 标记为 "x"
static void explore(char** grid, int i, int j) {
    grid[i][j] = 'x';
    if (i > 0 && grid[i - 1][j] == '1') explore(grid, i - 1, j);
    if (j > 0 && grid[i][j - 1] == '1') explore(grid, i, j - 1);
    if (i + 1 < g_n && grid[i + 1][j] == '1') explore(grid, i + 1, j);
    if (j + 1 < g_m && grid[i][j + 1] == '1') explore(grid, i, j + 1);
}

// 计算给定二维网格中岛屿的数量
int numIslands(char** grid, int gridSize, int* gridColSize) {
    if (gridSize == 0) return 0;
    g_n = gridSize;
    g_m = gridColSize[0];
    int res = 0;
    for (int i = 0; i < g_n; i++) {
        for (int j = 0; j < g_m; j++) {
            if (grid[i][j] == '1') {
                explore(grid, i, j);
                res += 1;
            }
        }
    }
    return res;
}
