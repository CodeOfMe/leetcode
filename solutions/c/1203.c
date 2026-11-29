// 1203. Sort Items by Groups Respecting Dependencies
#include "common.h"

// 简单动态整型数组
typedef struct { int* d; int len, cap; } Vec;
static void vec_push(Vec* v, int x) {
    if (v->len == v->cap) {
        v->cap = v->cap ? v->cap * 2 : 4;
        v->d = (int*)realloc(v->d, sizeof(int) * v->cap);
    }
    v->d[v->len++] = x;
}

// Kahn 拓扑排序；返回排序后的节点数，若成环返回 -1
static int topo_sort(int* points, int np, Vec* suc, int* indeg, int* order) {
    int* stack = (int*)malloc(sizeof(int) * (np ? np : 1));
    int top = 0;
    for (int i = 0; i < np; i++)
        if (indeg[points[i]] == 0) stack[top++] = points[i];
    int cnt = 0;
    while (top > 0) {
        int s = stack[--top];
        order[cnt++] = s;
        for (int k = 0; k < suc[s].len; k++) {
            int u = suc[s].d[k];
            if (--indeg[u] == 0) stack[top++] = u;
        }
    }
    free(stack);
    return cnt == np ? cnt : -1;
}

int* sortItems(int n, int m, int* group, int groupSize, int** beforeItems,
               int beforeItemsSize, int* beforeItemsColSize, int* returnSize) {
    (void)groupSize; (void)beforeItemsSize;
    // 给未分组物品分配新组号
    int mfinal = m;
    for (int i = 0; i < n; i++)
        if (group[i] == -1) group[i] = mfinal++;

    Vec* group2item = (Vec*)calloc(mfinal, sizeof(Vec));
    for (int i = 0; i < n; i++) vec_push(&group2item[group[i]], i);

    // 组间图 g_suc/g_indeg，组内物品图 t_suc/t_indeg
    Vec* g_suc = (Vec*)calloc(mfinal, sizeof(Vec));
    Vec* t_suc = (Vec*)calloc(n, sizeof(Vec));
    int* g_indeg = (int*)calloc(mfinal, sizeof(int));
    int* t_indeg = (int*)calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        for (int c = 0; c < beforeItemsColSize[i]; c++) {
            int j = beforeItems[i][c];
            if (group[i] == group[j]) { vec_push(&t_suc[j], i); t_indeg[i]++; }
            else { vec_push(&g_suc[group[j]], group[i]); g_indeg[group[i]]++; }
        }
    }

    // 先对组拓扑排序
    int* groups = (int*)malloc(sizeof(int) * mfinal);
    for (int i = 0; i < mfinal; i++) groups[i] = i;
    int* g_order = (int*)malloc(sizeof(int) * mfinal);
    int gn = topo_sort(groups, mfinal, g_suc, g_indeg, g_order);

    int* res = (int*)malloc(sizeof(int) * (n ? n : 1));
    int cnt = 0;
    if (gn == mfinal) {
        for (int gi = 0; gi < mfinal; gi++) {
            int g = g_order[gi];
            Vec* items = &group2item[g];
            int* i_order = (int*)malloc(sizeof(int) * (items->len ? items->len : 1));
            int in = topo_sort(items->d, items->len, t_suc, t_indeg, i_order);
            if (in != items->len) { free(i_order); cnt = -1; break; }
            for (int k = 0; k < items->len; k++) res[cnt++] = i_order[k];
            free(i_order);
        }
    } else {
        cnt = -1;
    }

    // 释放中间内存
    for (int i = 0; i < mfinal; i++) { free(group2item[i].d); free(g_suc[i].d); }
    for (int i = 0; i < n; i++) free(t_suc[i].d);
    free(group2item); free(g_suc); free(t_suc);
    free(g_indeg); free(t_indeg); free(groups); free(g_order);

    if (cnt != n) { *returnSize = 0; return res; } // 无法排序，返回空
    *returnSize = n;
    return res;
}
