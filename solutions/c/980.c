// 980. Unique Paths III
#include "common.h"

static int g_m, g_n, g_visit, g_walks;

// 深度优先搜索，参数为当前坐标 (i, j) 和已访问过的非障碍格子数量 visited
static void dfs(int** grid, int i, int j, int visited) {
    if (grid[i][j] == 2) {
        // 到达终点，检查是否所有非障碍格子都被访问过
        g_walks += (visited == g_visit);
        return;
    }
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};
    for (int d = 0; d < 4; d++) {
        int x = i + dx[d], y = j + dy[d];
        // 检查边界和障碍物
        if (x >= 0 && x < g_m && y >= 0 && y < g_n && grid[x][y] != -1) {
            grid[i][j] -= 1;  // 标记当前位置为已访问，防止重复访问
            dfs(grid, x, y, visited + 1);
            grid[i][j] += 1;  // 还原现场
        }
    }
}

int uniquePathsIII(int** grid, int gridSize, int* gridColSize) {
    g_m = gridSize;
    g_n = gridColSize[0];
    int obstacles = 0;
    for (int i = 0; i < g_m; i++)
        for (int j = 0; j < g_n; j++)
            if (grid[i][j] == -1) obstacles++;
    g_visit = g_m * g_n - obstacles;  // 需要访问的非障碍格子数量
    g_walks = 0;

    // 遍历整个网格，寻找起点并进行深度优先搜索
    for (int i = 0; i < g_m; i++) {
        for (int j = 0; j < g_n; j++) {
            if (grid[i][j] == 1) {
                grid[i][j] -= 1;  // 标记起点为已访问
                dfs(grid, i, j, 1);
            }
        }
    }
    return g_walks;
}
