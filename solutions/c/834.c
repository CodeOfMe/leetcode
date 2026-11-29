// 834. Sum of Distances in Tree
#include "common.h"

// 前向星存图 + 两次 DFS（与 Python 的 dfs/dfs2 一致）
static int *g_head, *g_to, *g_nxt, *g_res, *g_cnt, g_n;

static void dfs1(int root, int pre) {
    for (int e = g_head[root]; e != -1; e = g_nxt[e]) {
        int i = g_to[e];
        if (i != pre) {
            dfs1(i, root);
            g_cnt[root] += g_cnt[i];          // 累计子树节点数
            g_res[root] += g_res[i] + g_cnt[i];
        }
    }
}

static void dfs2(int root, int pre) {
    for (int e = g_head[root]; e != -1; e = g_nxt[e]) {
        int i = g_to[e];
        if (i != pre) {
            g_res[i] = g_res[root] - g_cnt[i] + g_n - g_cnt[i];
            dfs2(i, root);
        }
    }
}

int* sumOfDistancesInTree(int n, int** edges, int edgesSize, int* edgesColSize, int* returnSize) {
    (void)edgesColSize;
    g_n = n;
    g_res = (int*)malloc(sizeof(int) * (size_t)n);
    g_cnt = (int*)malloc(sizeof(int) * (size_t)n);
    g_head = (int*)malloc(sizeof(int) * (size_t)n);
    int m = 2 * edgesSize;
    g_to = (int*)malloc(sizeof(int) * (size_t)(m > 0 ? m : 1));
    g_nxt = (int*)malloc(sizeof(int) * (size_t)(m > 0 ? m : 1));
    for (int i = 0; i < n; i++) { g_head[i] = -1; g_res[i] = 0; g_cnt[i] = 1; }
    int e = 0;
    for (int k = 0; k < edgesSize; k++) {
        int i = edges[k][0], j = edges[k][1];
        g_to[e] = j; g_nxt[e] = g_head[i]; g_head[i] = e++;
        g_to[e] = i; g_nxt[e] = g_head[j]; g_head[j] = e++;
    }
    if (n > 0) { dfs1(0, -1); dfs2(0, -1); }
    *returnSize = n;
    free(g_head); free(g_to); free(g_nxt); free(g_cnt);
    return g_res;
}
