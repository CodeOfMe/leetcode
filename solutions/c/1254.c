// 1254. Number of Closed Islands
#include "common.h"

// DFS 标记访问（置 -1）。若某格子触及边界则非封闭。
// 统计所有值为 0 的起点中，DFS 返回封闭（true）的数量。
static bool dfs(int** grid, int m, int n, int i, int j) {
    grid[i][j] = -1;   // 标记已访问
    bool ret = true;
    int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    for (int d = 0; d < 4; d++) {
        int x = i + dx[d], y = j + dy[d];
        if (0 <= x && x < m && 0 <= y && y < n) {
            if (grid[x][y] == 0) ret = dfs(grid, m, n, x, y) && ret;
        } else {
            ret = false;   // 越界，非封闭
        }
    }
    return ret;
}

int closedIsland(int** grid, int gridSize, int* gridColSize) {
    int m = gridSize, n = gridColSize[0];
    int ans = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (grid[i][j] == 0) ans += dfs(grid, m, n, i, j);
    return ans;
}
