// 962. Maximum Width Ramp
#include "common.h"

typedef struct { int val, idx; } VI;

static int cmpVI(const void* a, const void* b) {
    int x = ((const VI*)a)->val, y = ((const VI*)b)->val;
    return (x > y) - (x < y);
}

int maxWidthRamp(int* A, int ASize) {
    // 数值 -> 该值出现的最小/最大下标；按值排序后逐元素扫描
    VI* arr = (VI*)malloc(sizeof(VI) * ASize);
    for (int i = 0; i < ASize; i++) { arr[i].val = A[i]; arr[i].idx = i; }
    qsort(arr, ASize, sizeof(VI), cmpVI); // 按值排序

    // 忠实还原 Python：对排序后的每个元素逐个更新 mx 与 ind（重复值会被多次处理）
    int ind = INT_MAX, mx = 0;
    int i = 0;
    while (i < ASize) {
        int j = i;
        int lo = arr[i].idx, hi = arr[i].idx;
        while (j + 1 < ASize && arr[j + 1].val == arr[i].val) {
            j++;
            if (arr[j].idx < lo) lo = arr[j].idx;
            if (arr[j].idx > hi) hi = arr[j].idx;
        }
        int count = j - i + 1;            // 该值出现次数，逐个模拟 Python 的逐元素循环
        for (int t = 0; t < count; t++) {
            if (ind != INT_MAX && hi - ind > mx) mx = hi - ind; // mx = max(mx, 该值最大下标 - ind)
            if (lo < ind) ind = lo;                              // ind = min(ind, 该值最小下标)
        }
        i = j + 1;
    }
    free(arr);
    return mx;
}
