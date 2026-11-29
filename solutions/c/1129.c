// 1129. Shortest Path with Alternating Colors
#include "common.h"

// 邻接表：edge[i][0] 红色出边，edge[i][1] 蓝色出边（动态分配，n 可达 500）
static int** g_edge[2];   // g_edge[0]=红邻接表, g_edge[1]=蓝邻接表（每个是 int* 数组）
static int* g_cnt[2];
static int** g_res;       // g_res[i][2]
static int INF;

// 从节点 i、颜色 mod 出发，步数 cnt（对应 Python 的 dfs）
static void dfs(int i, int mod, int cnt) {
    g_res[i][mod] = cnt;
    for (int k = 0; k < g_cnt[mod][i]; k++) {
        int v = g_edge[mod][i][k];
        if (cnt < g_res[v][1 - mod]) dfs(v, 1 - mod, cnt + 1);
    }
}

int* shortestAlternatingPaths(int n, int** red_edges, int red_edgesSize, int* redColSize,
                              int** blue_edges, int blue_edgesSize, int* blueColSize,
                              int* returnSize) {
    INF = 1 << 30; // 对应 float('inf')
    for (int c = 0; c < 2; c++) {
        g_edge[c] = (int**)calloc(n, sizeof(int*));
        g_cnt[c] = (int*)calloc(n, sizeof(int));
    }
    g_res = (int**)malloc(sizeof(int*) * n);
    for (int i = 0; i < n; i++) { g_res[i] = (int*)malloc(sizeof(int) * 2); g_res[i][0] = g_res[i][1] = INF; }

    // 统计每个节点的出度，再分配邻接表
    for (int e = 0; e < red_edgesSize; e++) g_cnt[0][red_edges[e][0]]++;
    for (int e = 0; e < blue_edgesSize; e++) g_cnt[1][blue_edges[e][0]]++;
    for (int i = 0; i < n; i++) {
        if (g_cnt[0][i]) g_edge[0][i] = (int*)malloc(sizeof(int) * g_cnt[0][i]);
        if (g_cnt[1][i]) g_edge[1][i] = (int*)malloc(sizeof(int) * g_cnt[1][i]);
    }
    int* fill = (int*)calloc(n, sizeof(int));
    for (int e = 0; e < red_edgesSize; e++) { int u = red_edges[e][0]; g_edge[0][u][fill[u]++] = red_edges[e][1]; }
    for (int e = 0; e < blue_edgesSize; e++) { int u = blue_edges[e][0]; g_edge[1][u][fill[u]++] = blue_edges[e][1]; }
    free(fill);

    dfs(0, 0, 0); // 红色起点
    dfs(0, 1, 0); // 蓝色起点

    int* res = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) {
        int mn = g_res[i][0] < g_res[i][1] ? g_res[i][0] : g_res[i][1];
        res[i] = (mn != INF) ? mn : -1;
    }
    *returnSize = n;

    for (int c = 0; c < 2; c++) {
        for (int i = 0; i < n; i++) free(g_edge[c][i]);
        free(g_edge[c]); free(g_cnt[c]);
    }
    for (int i = 0; i < n; i++) free(g_res[i]);
    free(g_res);
    return res;
}
