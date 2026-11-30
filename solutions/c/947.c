// 947. Most Stones Removed with Same Row or Column
#include "common.h"

// 移除石子问题：DFS 统计独立岛数量，答案 = 石子数 - 岛数。
// 两点若同行或同列则连通。这里用邻接表（展平存储）忠实还原 Python 里
// 基于 rows/cols 索引的 DFS：从每个未访问点起 DFS，访问过的点标记为已访问。

static int* g_adj;      // 邻接表，展平存储
static int* g_adjStart; // 每个点的邻接起始位置
static int* g_adjLen;   // 每个点的邻接长度
static bool* g_visited;

static void dfs(int u) {
    if (g_visited[u]) return;
    g_visited[u] = true; // discard 该点
    for (int k = g_adjStart[u]; k < g_adjStart[u] + g_adjLen[u]; k++) {
        int v = g_adj[k];
        if (!g_visited[v]) dfs(v);
    }
}

int removeStones(int** stones, int stonesSize, int* stonesColSize) {
    int n = stonesSize;
    if (n == 0) return 0;

    // 构建邻接：两点同行或同列则相连
    g_adjLen = (int*)calloc(n, sizeof(int));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (i != j && (stones[i][0] == stones[j][0] || stones[i][1] == stones[j][1]))
                g_adjLen[i]++;
    g_adjStart = (int*)malloc(sizeof(int) * n);
    int total = 0;
    for (int i = 0; i < n; i++) { g_adjStart[i] = total; total += g_adjLen[i]; }
    g_adj = (int*)malloc(sizeof(int) * (total > 0 ? total : 1));
    int* fill = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) fill[i] = g_adjStart[i];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (i != j && (stones[i][0] == stones[j][0] || stones[i][1] == stones[j][1]))
                g_adj[fill[i]++] = j;
    free(fill);

    g_visited = (bool*)calloc(n, sizeof(bool));
    int island = 0;
    for (int i = 0; i < n; i++) {
        if (!g_visited[i]) { dfs(i); island++; }
    }
    free(g_adj); free(g_adjStart); free(g_adjLen); free(g_visited);
    return n - island;
}
