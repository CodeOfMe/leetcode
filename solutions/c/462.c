// 462. Minimum Moves to Equal Array Elements II
#include "common.h"

static int cmpInt(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

// 排序后取中位数 m = nums[(n-1)/2]，答案是把所有元素移到中位数的总距离
int minMoves2(int* nums, int numsSize) {
    qsort(nums, numsSize, sizeof(int), cmpInt);
    int m = nums[(numsSize - 1) / 2];
    long long res = 0;
    for (int i = 0; i < numsSize; i++) res += llabs((long long)nums[i] - m);
    return (int)res;
}
