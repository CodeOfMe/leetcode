// 1219. Path with Maximum Gold
#include "common.h"

// dfs 辅助函数：在当前格 (i,j) 累计值为 value 时继续向四方向搜索
static void dfs1219(int** grid, int m, int n, int i, int j, int value,
                    int** dp, int** seen) {
    seen[i][j] = 1;                       // 标记当前位置已访问
    if (value > dp[i][j]) dp[i][j] = value; // 更新当前位置的最大值

    static const int dx[4] = {-1, 1, 0, 0};
    static const int dy[4] = {0, 0, -1, 1};
    for (int t = 0; t < 4; t++) {
        int x = i + dx[t], y = j + dy[t];
        if (0 <= x && x < m && 0 <= y && y < n && grid[x][y] > 0 && !seen[x][y]) {
            dfs1219(grid, m, n, x, y, value + grid[x][y], dp, seen);
        }
    }
    seen[i][j] = 0;                       // 回溯：移除当前节点
}

int getMaximumGold(int** grid, int gridSize, int* gridColSize) {
    int m = gridSize, n = gridColSize[0];
    int** dp = (int**)malloc(sizeof(int*) * m);
    int** seen = (int**)malloc(sizeof(int*) * m);
    for (int i = 0; i < m; i++) {
        dp[i] = (int*)calloc(n, sizeof(int));
        seen[i] = (int*)calloc(n, sizeof(int));
    }

    // 遍历整个网格，寻找起点并进行深度优先搜索
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j]) {
                dfs1219(grid, m, n, i, j, grid[i][j], dp, seen);
            }
        }
    }

    int res = 0;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (dp[i][j] > res) res = dp[i][j];
        }
        free(dp[i]); free(seen[i]);
    }
    free(dp); free(seen);
    return res;
}
