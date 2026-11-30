// 215. Kth Largest Element in an Array
#include "common.h"

static int cmp_asc(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

// Python 用 heapq.nlargest(k, nums)[-1]，即第 k 大元素；排序后取 nums[n-k] 等价
int findKthLargest(int* nums, int numsSize, int k) {
    qsort(nums, numsSize, sizeof(int), cmp_asc);
    return nums[numsSize - k];
}
