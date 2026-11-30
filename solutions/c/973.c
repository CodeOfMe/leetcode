// 973. K Closest Points to Origin
#include "common.h"

// 按到原点距离平方排序后取前 K 个点，忠实还原 Python 的 sorted(key=...)。
static int** g_points;
static long long dist2(const int* p) { return (long long)p[0] * p[0] + (long long)p[1] * p[1]; }
static int cmp_idx(const void* a, const void* b) {
    long long da = dist2(g_points[*(int*)a]), db = dist2(g_points[*(int*)b]);
    return da < db ? -1 : (da > db ? 1 : 0);
}

int** kClosest(int** points, int pointsSize, int* pointsColSize, int k, int* returnSize, int** returnColumnSizes) {
    g_points = points;
    int* idx = (int*)malloc(sizeof(int) * pointsSize);
    for (int i = 0; i < pointsSize; i++) idx[i] = i;
    qsort(idx, pointsSize, sizeof(int), cmp_idx);

    int** res = (int*)malloc(sizeof(int*) * k);
    int* cols = (int*)malloc(sizeof(int) * k);
    for (int t = 0; t < k; t++) {
        int i = idx[t];
        int cv = pointsColSize ? pointsColSize[i] : 2;
        res[t] = (int*)malloc(sizeof(int) * cv);
        memcpy(res[t], points[i], sizeof(int) * cv);
        cols[t] = cv;
    }
    free(idx);
    *returnSize = k;
    *returnColumnSizes = cols;
    return res;
}
