// 417. Pacific Atlantic Water Flow
#include "common.h"

// 从太平洋/大西洋边界出发做 DFS：水能从某格流向海洋，当且仅当存在一条非递减路径通向边界。
// pac/atl 分别记录能流入太平洋/大西洋的格子，交集即为答案。

static int g_m, g_n;
static int* g_h;          // 高度矩阵展平，索引 i*n+j
static char* g_pac;
static char* g_atl;

static void explore(int i, int j, char* ocean) {
    ocean[i * g_n + j] = 1;
    int cur = g_h[i * g_n + j];
    // 上
    if (i > 0 && !ocean[(i - 1) * g_n + j] && g_h[(i - 1) * g_n + j] >= cur)
        explore(i - 1, j, ocean);
    // 下
    if (i + 1 < g_m && !ocean[(i + 1) * g_n + j] && g_h[(i + 1) * g_n + j] >= cur)
        explore(i + 1, j, ocean);
    // 左
    if (j > 0 && !ocean[i * g_n + (j - 1)] && g_h[i * g_n + (j - 1)] >= cur)
        explore(i, j - 1, ocean);
    // 右
    if (j + 1 < g_n && !ocean[i * g_n + (j + 1)] && g_h[i * g_n + (j + 1)] >= cur)
        explore(i, j + 1, ocean);
}

int** pacificAtlantic(int** heights, int heightsSize, int* heightsColSize,
                      int* returnSize, int** returnColumnSizes) {
    int m = heightsSize, n = heightsColSize[0];
    if (m == 0 || n == 0) { *returnSize = 0; *returnColumnSizes = NULL; return NULL; }
    g_m = m; g_n = n;

    g_h = (int*)malloc(sizeof(int) * m * n);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++) g_h[i * n + j] = heights[i][j];

    g_pac = (char*)calloc(m * n, 1);
    g_atl = (char*)calloc(m * n, 1);

    // 从边界出发标记可达海洋的格子
    for (int i = 0; i < m; i++) {
        if (!g_pac[i * n + 0]) explore(i, 0, g_pac);          // 左边界（太平洋）
        if (!g_atl[(m - 1) * n + i]) explore(m - 1, i, g_atl); // 下边界（大西洋）
    }
    for (int j = 0; j < n; j++) {
        if (!g_pac[0 * n + j]) explore(0, j, g_pac);          // 上边界（太平洋）
        if (!g_atl[j * n + (n - 1)]) explore(j, n - 1, g_atl); // 右边界（大西洋）
    }

    // 收集同时可达两大洋的格子
    int** res = (int**)malloc(sizeof(int*) * m * n);
    int* colSizes = (int*)malloc(sizeof(int) * m * n);
    int cnt = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (g_pac[i * n + j] && g_atl[i * n + j]) {
                int* cell = (int*)malloc(sizeof(int) * 2);
                cell[0] = i; cell[1] = j;
                res[cnt] = cell; colSizes[cnt] = 2; cnt++;
            }

    free(g_h); free(g_pac); free(g_atl);
    *returnSize = cnt;
    *returnColumnSizes = colSizes;
    return res;
}
