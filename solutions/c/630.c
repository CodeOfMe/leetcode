// 630. Course Schedule III
#include "common.h"

// 最多能完成的课程数：按结束时间排序，贪心 + 大顶堆。
// 每次加入当前课程时长；若总时长超过该课程结束时间，则移除时长最大的一门。

// 大顶堆（存课程时长）
static void heap_up(int* h, int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[p] >= h[i]) break;
        int t = h[p]; h[p] = h[i]; h[i] = t;
        i = p;
    }
}
static void heap_down(int* h, int n, int i) {
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, m = i;
        if (l < n && h[l] > h[m]) m = l;
        if (r < n && h[r] > h[m]) m = r;
        if (m == i) break;
        int t = h[m]; h[m] = h[i]; h[i] = t;
        i = m;
    }
}
static void heap_push(int* h, int* sz, int v) { h[*sz] = v; heap_up(h, *sz); (*sz)++; }
static int heap_pop(int* h, int* sz) {
    int top = h[0];
    h[0] = h[*sz - 1];
    (*sz)--;
    heap_down(h, *sz, 0);
    return top;
}

// 按结束时间（courses[i][1]）排序的比较：courses 是指向 int[2] 的指针数组
static int cmp_by_end(const void* a, const void* b) {
    const int* x = *(const int* const*)a;
    const int* y = *(const int* const*)b;
    return x[1] - y[1];
}

int scheduleCourse(int** courses, int coursesSize, int* coursesColSize) {
    // 按结束时间排序
    qsort(courses, coursesSize, sizeof(courses[0]), cmp_by_end);

    int* pq = (int*)malloc(sizeof(int) * (coursesSize > 0 ? coursesSize : 1));
    int pqSize = 0;
    int start = 0;   // 当前已完成课程的时间总和

    for (int i = 0; i < coursesSize; i++) {
        int t = courses[i][0], end = courses[i][1];
        start += t;          // 加入当前课程所需时间
        heap_push(pq, &pqSize, t);   // 时长入大顶堆

        while (start > end) {        // 总时长超过结束时间
            start -= heap_pop(pq, &pqSize);   // 移除时长最大的课程
        }
    }

    int res = pqSize;
    free(pq);
    return res;
}
