// 463. Island Perimeter
#include "common.h"

// DFS 计算岛屿周长：每块陆地先加 4，遇到相邻陆地各减 1 条共享边
static int m, n;
static int **g;
static bool **used;
static int res;

static void dfs(int i, int j) {
    used[i][j] = true;   // 标记当前位置已访问
    res += 4;            // 每遇到一块陆地，初始周长加 4
    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};
    for (int d = 0; d < 4; d++) {
        int x = i + dx[d], y = j + dy[d];
        if (x >= 0 && x < m && y >= 0 && y < n && g[x][y]) {
            res -= 1;    // 相邻陆地减少一条边
            if (!used[x][y]) dfs(x, y);
        }
    }
}

int islandPerimeter(int** grid, int gridSize, int* gridColSize) {
    m = gridSize;
    n = gridColSize[0];
    g = grid;
    used = (bool**)malloc(sizeof(bool*) * m);
    for (int i = 0; i < m; i++) used[i] = (bool*)calloc(n, sizeof(bool));
    res = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (grid[i][j] == 1 && !used[i][j]) dfs(i, j);
    for (int i = 0; i < m; i++) free(used[i]);
    free(used);
    return res;
}
