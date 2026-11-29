// 1109. Corporate Flight Bookings
#include "common.h"

typedef struct { int pos; int val; } Event;

static int cmpEvent(const void* a, const void* b) {
    const Event* x = (const Event*)a;
    const Event* y = (const Event*)b;
    if (x->pos != y->pos) return x->pos - y->pos;
    return x->val - y->val;
}

// 把每个区间拆成 [i-1,+k] 与 [j,-k] 两个事件，排序后扫描填值
int* corpFlightBookings(int** bookings, int bookingsSize, int* bookingsColSize, int n, int* returnSize) {
    (void)bookingsColSize;
    int m = 2 * bookingsSize;
    Event* ev = (Event*)malloc(sizeof(Event) * (m > 0 ? m : 1));
    int k = 0;
    for (int t = 0; t < bookingsSize; t++) {
        int i = bookings[t][0], j = bookings[t][1], seat = bookings[t][2];
        ev[k].pos = i - 1; ev[k].val = seat; k++;
        ev[k].pos = j;     ev[k].val = -seat; k++;
    }
    qsort(ev, m, sizeof(Event), cmpEvent);

    int* res = (int*)calloc(n, sizeof(int));
    *returnSize = n;
    int idx = 0, cur = 0;
    for (int t = 0; t < m; t++) {
        while (idx < ev[t].pos) {
            res[idx] = cur;
            idx++;
        }
        cur += ev[t].val;
    }
    while (idx < n) { res[idx] = cur; idx++; }
    free(ev);
    return res;
}
