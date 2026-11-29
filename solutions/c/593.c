// 593. Valid Square
#include "common.h"

static long long dist2(int* a, int* b) {
    long long dx = (long long)a[0] - b[0];
    long long dy = (long long)a[1] - b[1];
    return dx * dx + dy * dy;
}

static int cmp_ll(const void* a, const void* b) {
    long long x = *(const long long*)a, y = *(const long long*)b;
    return (x > y) - (x < y);
}

// 判断四点能否构成非退化正方形：6 条点对距离去重后恰为 2 种且无 0
bool validSquare(int* p1, int* p1Size, int* p2, int* p2Size, int* p3, int* p3Size, int* p4, int* p4Size) {
    (void)p1Size; (void)p2Size; (void)p3Size; (void)p4Size;
    int* pts[4] = {p1, p2, p3, p4};
    long long d[6];
    int k = 0;
    for (int i = 0; i < 4; i++)
        for (int j = i + 1; j < 4; j++)
            d[k++] = dist2(pts[i], pts[j]);
    // 去重
    qsort(d, 6, sizeof(long long), cmp_ll);
    long long uniq[6];
    int m = 0;
    for (int i = 0; i < 6; i++)
        if (m == 0 || d[i] != uniq[m - 1]) uniq[m++] = d[i];
    return m == 2 && uniq[0] != 0 && uniq[1] != 0;
}
