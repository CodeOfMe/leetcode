// 850. Rectangle Area II
#include "common.h"

// 扫描线：按 y 方向处理矩形的上下边界事件，用 count 数组维护 x 区间覆盖次数
typedef struct { long long y, x1, x2, sig; } Event;

static int cmpEvent(const void* a, const void* b) {
    const Event* ea = (const Event*)a;
    const Event* eb = (const Event*)b;
    if (ea->y != eb->y) return ea->y < eb->y ? -1 : 1;
    if (ea->x1 != eb->x1) return ea->x1 < eb->x1 ? -1 : 1;
    if (ea->x2 != eb->x2) return ea->x2 < eb->x2 ? -1 : 1;
    if (ea->sig != eb->sig) return ea->sig < eb->sig ? -1 : 1;
    return 0;
}

static int cmpLL(const void* a, const void* b) {
    long long x = *(const long long*)a, y = *(const long long*)b;
    return x < y ? -1 : (x > y ? 1 : 0);
}

// 在升序去重数组里找值 v 的下标（v 一定存在）
static int indexOf(long long* xs, int n, long long v) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (xs[mid] == v) return mid;
        if (xs[mid] < v) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

int rectangleArea(int** rectangles, int rectanglesSize, int* rectanglesColSize) {
    int m = rectanglesSize;
    // 收集所有 x 边界点，外加 0，排序去重
    long long* xs = (long long*)malloc(sizeof(long long) * (2 * m + 1));
    int xn = 0;
    for (int i = 0; i < m; i++) {
        xs[xn++] = rectangles[i][0];
        xs[xn++] = rectangles[i][2];
    }
    xs[xn++] = 0;
    qsort(xs, xn, sizeof(long long), cmpLL);
    // 去重
    int un = 0;
    for (int i = 0; i < xn; i++) {
        if (i == 0 || xs[i] != xs[i - 1]) xs[un++] = xs[i];
    }
    xn = un;

    int* count = (int*)calloc(xn, sizeof(int));

    // 事件：下边界 +1，上边界 -1
    Event* L = (Event*)malloc(sizeof(Event) * 2 * m);
    int en = 0;
    for (int i = 0; i < m; i++) {
        long long x1 = rectangles[i][0], y1 = rectangles[i][1];
        long long x2 = rectangles[i][2], y2 = rectangles[i][3];
        L[en].y = y1; L[en].x1 = x1; L[en].x2 = x2; L[en].sig = 1; en++;
        L[en].y = y2; L[en].x1 = x1; L[en].x2 = x2; L[en].sig = -1; en++;
    }
    qsort(L, en, sizeof(Event), cmpEvent);

    const long long MOD = 1000000007LL;
    long long cur_y = 0, cur_x_sum = 0, area = 0;
    for (int e = 0; e < en; e++) {
        long long y = L[e].y, x1 = L[e].x1, x2 = L[e].x2;
        int sig = (int)L[e].sig;
        area = (area + (y - cur_y) % MOD * (cur_x_sum % MOD)) % MOD;
        cur_y = y;

        int i1 = indexOf(xs, xn, x1), i2 = indexOf(xs, xn, x2);
        for (int i = i1; i < i2; i++) count[i] += sig;

        // 重新统计被覆盖的 x 总长度
        cur_x_sum = 0;
        for (int i = 0; i + 1 < xn; i++) {
            if (count[i]) cur_x_sum += xs[i + 1] - xs[i];
        }
    }
    free(xs); free(count); free(L);
    return (int)area;
}
