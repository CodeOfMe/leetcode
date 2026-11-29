// 594. Longest Harmonious Subsequence
#include "common.h"

static int cmp_int594(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int findLHS(int* nums, int numsSize) {
    // 排序后统计每个不同值及其出现次数
    int* sorted = (int*)malloc(sizeof(int) * (size_t)numsSize);
    memcpy(sorted, nums, sizeof(int) * (size_t)numsSize);
    qsort(sorted, (size_t)numsSize, sizeof(int), cmp_int594);

    int* uniq = (int*)malloc(sizeof(int) * (size_t)numsSize);
    int* cnt = (int*)malloc(sizeof(int) * (size_t)numsSize);
    int m = 0;
    for (int i = 0; i < numsSize; i++) {
        if (m == 0 || sorted[i] != uniq[m - 1]) {
            uniq[m] = sorted[i]; cnt[m] = 1; m++;
        } else {
            cnt[m - 1]++;
        }
    }

    int res = 0;
    for (int i = 0; i + 1 < m; i++) {
        if (uniq[i] + 1 == uniq[i + 1]) {
            int v = cnt[i] + cnt[i + 1];
            if (v > res) res = v;
        }
    }
    free(sorted); free(uniq); free(cnt);
    return res;
}
