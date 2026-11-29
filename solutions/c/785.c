// 785. Is Graph Bipartite?
#include "common.h"

static int* g_side;
static int** g_graph;
static int* g_col;

// 深度优先搜索：给邻接点分配相反的"侧"，若发现同侧冲突返回 false
static bool dfs(int node) {
    for (int k = 0; k < g_col[node]; k++) {
        int v = g_graph[node][k];
        if (g_side[v] == 0) {
            g_side[v] = -g_side[node];
            if (!dfs(v)) return false;
        } else if (g_side[v] == g_side[node]) {
            return false;
        }
    }
    return true;
}

// 判断图是否为二分图
bool isBipartite(int** graph, int graphSize, int* graphColSize) {
    g_graph = graph; g_col = graphColSize;
    g_side = (int*)malloc(sizeof(int) * graphSize);
    for (int i = 0; i < graphSize; i++) g_side[i] = 0;   // 0 表示未访问

    for (int i = 0; i < graphSize; i++) {
        if (g_side[i] == 0) g_side[i] = 1;
        if (!dfs(i)) { free(g_side); return false; }
    }
    free(g_side);
    return true;
}
