// 685. Redundant Connection II
#include "common.h"

static int par[1001];

static int rootFind(int i) {
    return par[i] == i ? i : rootFind(par[i]);
}

int* findRedundantDirectedConnection(int** edges, int edgesSize, int* edgesColSize, int* returnSize) {
    int n = edgesSize;
    int* u = (int*)malloc(sizeof(int) * n);
    int* v = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) { u[i] = edges[i][0]; v[i] = edges[i][1]; }

    // a 为 0 代表 Python 中的 None
    for (int i = 0; i <= n; i++) par[i] = 0;
    int a = 0, b = 0, c = 0;
    for (int i = 0; i < n; i++) {
        if (par[v[i]]) {
            // 已有指向 v[i] 的父节点，记录候选边
            a = par[v[i]];
            b = u[i];
            c = v[i];
            u[i] = 0;   // 把重复边起点置 0，第二轮跳过
        } else {
            par[v[i]] = u[i];
        }
    }

    // 重置父节点数组，初始化为自身索引
    for (int i = 0; i <= n; i++) par[i] = i;

    int* res = (int*)malloc(sizeof(int) * 2);
    for (int i = 0; i < n; i++) {
        if (u[i]) {
            if (rootFind(u[i]) == v[i]) {
                if (a) { res[0] = a; res[1] = c; }
                else   { res[0] = u[i]; res[1] = v[i]; }
                *returnSize = 2; free(u); free(v); return res;
            }
            par[v[i]] = u[i];
        }
    }
    res[0] = b; res[1] = c;
    *returnSize = 2; free(u); free(v); return res;
}
