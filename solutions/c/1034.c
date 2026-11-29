// 1034. Coloring A Border
#include "common.h"

// 用文件内静态上下文承载 DFS 需要的数据，避免层层传参
static int g_m, g_n, g_tar, g_color;
static int** g_grid;   // 原始网格（全程不修改，判断邻居颜色要用原值）
static int** g_out;    // 拷贝出来的结果网格，边界先标 0，最后统一上色
static char* g_seen;   // 访问标记，按 i * n + j 扁平化

static void dfs1034(int i, int j) {
    g_seen[i * g_n + j] = 1;    // 记录已访问的单元格

    // 不是内部点，或四邻颜色不全等于目标颜色，说明是边界，先标 0 占位
    if (!(i > 0 && i < g_m - 1 && j > 0 && j < g_n - 1 &&
          g_grid[i - 1][j] == g_tar && g_grid[i + 1][j] == g_tar &&
          g_grid[i][j - 1] == g_tar && g_grid[i][j + 1] == g_tar)) {
        g_out[i][j] = 0;
    }

    static const int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (int k = 0; k < 4; k++) {
        int x = i + dirs[k][0], y = j + dirs[k][1];
        if (x >= 0 && x < g_m && y >= 0 && y < g_n &&
            g_grid[x][y] == g_tar && !g_seen[x * g_n + y]) {
            dfs1034(x, y);
        }
    }
}

int** colorBorder(int** grid, int gridSize, int* gridColSize,
                  int r0, int c0, int color,
                  int* returnSize, int** returnColumnSizes) {
    int m = gridSize, n = gridColSize[0];

    // 深拷贝原始网格用于着色
    int** out = (int**)malloc(sizeof(int*) * m);
    for (int i = 0; i < m; i++) {
        out[i] = (int*)malloc(sizeof(int) * n);
        for (int j = 0; j < n; j++) out[i][j] = grid[i][j];
    }

    g_m = m; g_n = n; g_tar = grid[r0][c0]; g_color = color;
    g_grid = grid; g_out = out;
    g_seen = (char*)calloc((size_t)m * n, 1);

    dfs1034(r0, c0);   // 从起点开始深搜

    // 把标记为 0 的边界单元格填成新颜色
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (out[i][j] == 0) out[i][j] = g_color;

    free(g_seen);
    *returnSize = m;
    *returnColumnSizes = (int*)malloc(sizeof(int) * m);
    for (int i = 0; i < m; i++) (*returnColumnSizes)[i] = n;
    return out;
}
