// 1040. Moving Stones Until Consecutive II
#include "common.h"

static int cmp_int(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int* numMovesStonesII(int* A, int ASize, int* returnSize) {
    int n = ASize;
    int* B = (int*)malloc(sizeof(int) * n);
    memcpy(B, A, sizeof(int) * n);
    qsort(B, n, sizeof(int), cmp_int);

    // high = max(两端留空位, 去掉一端后内部空位)
    int high = B[n - 1] - B[0] + 1 - n;
    int alt = B[n - 2] - B[1] + 1;
    if (alt > high) high = alt;

    // 滑动窗口求最少移动次数
    int low = n;
    int i = 0;
    for (int j = 0; j < n; j++) {
        while (B[j] - B[i] >= n) i++;
        if (j - i + 1 == n - 1 && B[j] - B[i] == n - 2) {
            // 窗口内有 n-1 颗且间隔正好 n-2，需 2 步
            if (2 < low) low = 2;
        } else {
            int v = n - (j - i + 1);
            if (v < low) low = v;
        }
    }

    int* res = (int*)malloc(sizeof(int) * 2);
    res[0] = low; res[1] = high;
    *returnSize = 2;
    free(B);
    return res;
}
