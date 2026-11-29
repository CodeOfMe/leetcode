// 1037. Valid Boomerang
#include "common.h"

// 三点共线的判定：用叉积（等价于斜率不相等），避免除法。
// (p0.x - p1.x) * (p0.y - p2.y) != (p0.x - p2.x) * (p0.y - p1.y) 则不共线。
bool isBoomerang(int** p, int pSize, int* pColSize) {
    (void)pSize;
    (void)pColSize;
    long long a = (long long)(p[0][0] - p[1][0]) * (long long)(p[0][1] - p[2][1]);
    long long b = (long long)(p[0][0] - p[2][0]) * (long long)(p[0][1] - p[1][1]);
    return a != b;
}
