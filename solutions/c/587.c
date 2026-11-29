// 587. Erect the Fence
#include "common.h"

// Andrew 单调链：返回点集的凸包顶点（去重后返回点列表）
typedef struct { int x, y; } Pt587;

static int cmpPt587(const void* a, const void* b) {
    const Pt587* pa = (const Pt587*)a;
    const Pt587* pb = (const Pt587*)b;
    if (pa->x != pb->x) return pa->x < pb->x ? -1 : 1;
    if (pa->y != pb->y) return pa->y < pb->y ? -1 : 1;
    return 0;
}

// 计算 OA 和 OB 向量的叉积（三维向量积的 z 分量）
static long long cross587(const Pt587* o, const Pt587* a, const Pt587* b) {
    return (long long)(a->x - o->x) * (b->y - o->y) - (long long)(a->y - o->y) * (b->x - o->x);
}

int** outerTrees(int** points, int pointsSize, int* pointsColSize, int* returnSize, int** returnColumnSizes) {
    (void)pointsColSize;
    // 按字典序排序点对
    Pt587* pts = (Pt587*)malloc(sizeof(Pt587) * (size_t)(pointsSize > 0 ? pointsSize : 1));
    for (int i = 0; i < pointsSize; i++) { pts[i].x = points[i][0]; pts[i].y = points[i][1]; }
    qsort(pts, (size_t)pointsSize, sizeof(Pt587), cmpPt587);

    // 构建下凸包
    Pt587* lower = (Pt587*)malloc(sizeof(Pt587) * (size_t)(pointsSize > 0 ? pointsSize : 1));
    int lsz = 0;
    for (int i = 0; i < pointsSize; i++) {
        while (lsz >= 2 && cross587(&lower[lsz - 2], &lower[lsz - 1], &pts[i]) < 0) lsz--;
        lower[lsz++] = pts[i];
    }
    // 构建上凸包
    Pt587* upper = (Pt587*)malloc(sizeof(Pt587) * (size_t)(pointsSize > 0 ? pointsSize : 1));
    int usz = 0;
    for (int i = pointsSize - 1; i >= 0; i--) {
        while (usz >= 2 && cross587(&upper[usz - 2], &upper[usz - 1], &pts[i]) < 0) usz--;
        upper[usz++] = pts[i];
    }
    // 下凸包 + 上凸包 合并
    Pt587* all = (Pt587*)malloc(sizeof(Pt587) * (size_t)(lsz + usz + 1));
    int n = 0;
    for (int i = 0; i < lsz; i++) all[n++] = lower[i];
    for (int i = 0; i < usz; i++) all[n++] = upper[i];
    // 去重
    qsort(all, (size_t)n, sizeof(Pt587), cmpPt587);
    int m = 0;
    for (int i = 0; i < n; i++) {
        if (m == 0 || all[i].x != all[m - 1].x || all[i].y != all[m - 1].y) all[m++] = all[i];
    }

    int** res = (int**)malloc(sizeof(int*) * (size_t)m);
    *returnColumnSizes = (int*)malloc(sizeof(int) * (size_t)m);
    for (int i = 0; i < m; i++) {
        res[i] = (int*)malloc(sizeof(int) * 2);
        res[i][0] = all[i].x; res[i][1] = all[i].y;
        (*returnColumnSizes)[i] = 2;
    }
    *returnSize = m;
    free(pts); free(lower); free(upper); free(all);
    return res;
}
