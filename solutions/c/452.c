// 452. Minimum Number of Arrows to Burst Balloons
#include "common.h"

// 按区间结束位置排序，贪心：起点大于当前箭位置则加一支箭
static int cmp_end(const void* a, const void* b) {
    int* pa = *(int**)a;
    int* pb = *(int**)b;
    if (pa[1] < pb[1]) return -1;
    if (pa[1] > pb[1]) return 1;
    return 0;
}

int findMinArrowShots(int** points, int pointsSize, int* pointsColSize) {
    (void)pointsColSize;
    if (pointsSize == 0) return 0;
    qsort(points, pointsSize, sizeof(int*), cmp_end);
    int res = 1;
    int curr = points[0][1];
    for (int i = 0; i < pointsSize; i++) {
        if (points[i][0] > curr) { res++; curr = points[i][1]; }
    }
    return res;
}
