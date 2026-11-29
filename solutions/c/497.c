// 497. Random Point in Non-overlapping Rectangles
#include "common.h"

// 仿 Python：ranges 为各矩形面积的前缀和；pick 时在 [1, total] 随机取 t，
// 二分定位到对应矩形，再在该矩形内随机取点。
typedef struct {
    int** rects;
    int rectsSize;
    long long* ranges;  // 前缀和
    long long total;
} Solution;

Solution* solutionCreate(int** rects, int rectsSize, int* rectColSize) {
    Solution* s = (Solution*)malloc(sizeof(Solution));
    s->rects = rects;
    s->rectsSize = rectsSize;
    s->ranges = (long long*)malloc(sizeof(long long) * rectsSize);
    long long sm = 0;
    for (int i = 0; i < rectsSize; i++) {
        long long w = (long long)rects[i][2] - rects[i][0] + 1;
        long long h = (long long)rects[i][3] - rects[i][1] + 1;
        sm += w * h;
        s->ranges[i] = sm;
    }
    s->total = sm;
    return s;
}

int* solutionPick(Solution* obj, int* returnSize) {
    long long t = (long long)(rand() % obj->total) + 1;  // [1, total]
    // 找第一个 ranges[idx] >= t
    int lo = 0, hi = obj->rectsSize - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (obj->ranges[mid] >= t) hi = mid;
        else lo = mid + 1;
    }
    int idx = lo;
    int* r = obj->rects[idx];
    int* res = (int*)malloc(sizeof(int) * 2);
    int x1 = r[0], y1 = r[1], x2 = r[2], y2 = r[3];
    res[0] = x1 + rand() % (x2 - x1 + 1);
    res[1] = y1 + rand() % (y2 - y1 + 1);
    *returnSize = 2;
    return res;
}

void solutionFree(Solution* obj) {
    free(obj->ranges);
    free(obj);
}
