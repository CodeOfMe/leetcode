// 802. Find Eventual Safe States
#include "common.h"

// DFS 三色标记：visited==0 表示本轮回路中，1 安全，-1 未访问。
static int** g_graph;
static int* g_cols;
static int* g_visited;
static int* g_res;
static int g_resSize;

static bool explore(int i) {
    g_visited[i] = 0;
    for (int t = 0; t < g_cols[i]; t++) {
        int v = g_graph[i][t];
        if (g_visited[v] == 0 || (g_visited[v] == -1 && explore(v))) return true;
    }
    g_visited[i] = 1;
    g_res[g_resSize++] = i;
    return false;
}

static int cmp_int(const void* a, const void* b) {
    return (*(const int*)a) - (*(const int*)b);
}

int* eventualSafeNodes(int** graph, int graphSize, int* graphColSize, int* returnSize) {
    g_graph = graph; g_cols = graphColSize;
    g_visited = (int*)malloc(sizeof(int) * graphSize);
    g_res = (int*)malloc(sizeof(int) * graphSize);
    g_resSize = 0;
    for (int i = 0; i < graphSize; i++) g_visited[i] = -1;
    for (int i = 0; i < graphSize; i++) {
        if (g_visited[i] == -1) explore(i);
    }
    qsort(g_res, g_resSize, sizeof(int), cmp_int);
    free(g_visited);
    *returnSize = g_resSize;
    int* out = g_res;
    return out;
}
