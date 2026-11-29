// 1187. Make Array Strictly Increasing
#include "common.h"

// 在升序数组 a 中找第一个 > key 的下标（bisect_right）
static int bisect_right(const int* a, int n, int key) {
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1; else r = m;
    }
    return l;
}

// qsort 比较器
static int cmp_int(const void* x, const void* y) {
    return (*(const int*)x) - (*(const int*)y);
}

// 向 (keys,vals) 状态表里合并 key 对应的最小值
static void dp_put(int* keys, int* vals, int* sz, int key, int val) {
    for (int i = 0; i < *sz; i++) {
        if (keys[i] == key) { if (val < vals[i]) vals[i] = val; return; }
    }
    keys[*sz] = key; vals[*sz] = val; (*sz)++;
}

int makeArrayIncreasing(int* arr1, int arr1Size, int* arr2, int arr2Size) {
    // 对 arr2 排序，便于二分查找
    qsort(arr2, arr2Size, sizeof(int), cmp_int);

    // dp 状态：key=上一元素值, val=最小交换次数；初始 {-1:0}
    int *keys = (int*)malloc(sizeof(int) * (arr1Size + 2));
    int *vals = (int*)malloc(sizeof(int) * (arr1Size + 2));
    int sz = 1; keys[0] = -1; vals[0] = 0;

    int *nkeys = (int*)malloc(sizeof(int) * (arr1Size + 2));
    int *nvals = (int*)malloc(sizeof(int) * (arr1Size + 2));

    for (int idx = 0; idx < arr1Size; idx++) {
        int i = arr1[idx];
        int nsz = 0;
        for (int k = 0; k < sz; k++) {
            int key = keys[k], cost = vals[k];
            if (i > key) dp_put(nkeys, nvals, &nsz, i, cost);          // 直接继承
            int loc = bisect_right(arr2, arr2Size, key);                // 用 arr2 替换
            if (loc < arr2Size) dp_put(nkeys, nvals, &nsz, arr2[loc], cost + 1);
        }
        sz = nsz;
        for (int t = 0; t < sz; t++) { keys[t] = nkeys[t]; vals[t] = nvals[t]; }
    }

    int res = INT_MAX;
    for (int k = 0; k < sz; k++) if (vals[k] < res) res = vals[k];
    free(keys); free(vals); free(nkeys); free(nvals);
    return sz ? res : -1;
}
