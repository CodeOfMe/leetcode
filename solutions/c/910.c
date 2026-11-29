// 910. Smallest Range II
#include "common.h"

static int cmp_int(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int smallestRangeII(int* nums, int numsSize, int k) {
    // 排序后枚举分割点：小的加 K，大的减 K，使极差最小
    qsort(nums, numsSize, sizeof(int), cmp_int);
    int min_range = nums[numsSize - 1] - nums[0];
    for (int i = 0; i < numsSize - 1; i++) {
        int max_val = nums[numsSize - 1] - k > nums[i] + k ? nums[numsSize - 1] - k : nums[i] + k;
        int min_val = nums[0] + k < nums[i + 1] - k ? nums[0] + k : nums[i + 1] - k;
        int cur = max_val - min_val;
        if (cur < min_range) min_range = cur;
    }
    return min_range;
}
