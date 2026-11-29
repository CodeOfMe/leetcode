// 851. Loud and Rich
#include "common.h"

// 邻接表 edges[p] 存所有比 p 富有的人，DFS + 记忆化求每个节点子图中最安静的人
static int** g_edges;   // g_edges[i][0] 为邻居数，其后为邻居下标
static int g_n;
static int* g_quiet;
static int* g_memo;     // -1 表示未计算
static int* g_res;

static int explore(int i) {
    if (g_memo[i] != -1) return g_memo[i];
    int cur_min = i;
    int cnt = g_edges[i][0];
    for (int k = 0; k < cnt; k++) {
        int v = g_edges[i][1 + k];
        int cur = explore(v);
        if (g_quiet[cur] < g_quiet[cur_min]) cur_min = cur;
    }
    g_res[i] = g_memo[i] = cur_min;
    return cur_min;
}

int* loudAndRich(int** richer, int richerSize, int* richerColSize, int* quiet, int quietSize, int* returnSize) {
    g_n = quietSize;
    g_quiet = quiet;
    // 每个节点最多 richerSize 个邻居，保守分配；首格存邻居数
    g_edges = (int**)malloc(sizeof(int*) * g_n);
    for (int i = 0; i < g_n; i++) {
        g_edges[i] = (int*)calloc(richerSize + 1, sizeof(int));
    }
    for (int i = 0; i < richerSize; i++) {
        int r = richer[i][0], p = richer[i][1];
        int c = g_edges[p][0]++;
        g_edges[p][1 + c] = r;
    }
    g_memo = (int*)malloc(sizeof(int) * g_n);
    for (int i = 0; i < g_n; i++) g_memo[i] = -1;
    g_res = (int*)malloc(sizeof(int) * g_n);
    for (int i = 0; i < g_n; i++) g_res[i] = i;

    for (int i = 0; i < g_n; i++) explore(i);

    for (int i = 0; i < g_n; i++) free(g_edges[i]);
    free(g_edges);
    free(g_memo);
    *returnSize = g_n;
    return g_res;
}
