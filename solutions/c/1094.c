// 1094. Car Pooling
#include "common.h"

// 事件 (time, passenger_change)。Python 用最小堆按 (time, change) 弹出；
// 这里把所有事件按 (time, change) 升序排序，等价于堆的弹出顺序。
typedef struct { int time; int change; } Ev1094;

static int cmp1094(const void* a, const void* b) {
    const Ev1094* x = (const Ev1094*)a;
    const Ev1094* y = (const Ev1094*)b;
    if (x->time != y->time) return x->time - y->time;
    return x->change - y->change;
}

// 若全程载客量都不超过 capacity 返回 true，否则 false
bool carPooling(int** trips, int tripsSize, int* tripsColSize, int capacity) {
    Ev1094* heap = (Ev1094*)malloc(sizeof(Ev1094) * tripsSize * 2);
    int hsz = 0;
    // 遍历每个行程，按上下车时间加入事件
    for (int k = 0; k < tripsSize; k++) {
        int a = trips[k][0], b = trips[k][1], c = trips[k][2];
        heap[hsz].time = b; heap[hsz].change = a; hsz++;   // 上车站点
        heap[hsz].time = c; heap[hsz].change = -a; hsz++;  // 下车站点（负数表示下车乘客）
    }
    qsort(heap, hsz, sizeof(Ev1094), cmp1094);

    int cur = 0; // 当前载客量
    // 遍历事件，处理每个事件
    for (int i = 0; i < hsz; i++) {
        cur += heap[i].change;
        if (cur > capacity) { free(heap); return false; } // 超过容量限制
    }
    free(heap);
    return true; // 全程未超出载客量
}
