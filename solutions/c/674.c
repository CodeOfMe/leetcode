// 674. Longest Continuous Increasing Subsequence
#include "common.h"

// 一次遍历，维护当前连续递增长度 curr 与全局最大 mx。
int findLengthOfLCIS(int* nums, int numsSize) {
    if (numsSize == 0) return 0;          // 空数组直接返回 0
    int curr = 1, mx = 1;
    for (int i = 0; i + 1 < numsSize; i++) {
        if (nums[i + 1] > nums[i]) {      // 后一个大于前一个，延续递增段
            curr++;
            if (curr > mx) mx = curr;
        } else {
            curr = 1;                     // 否则重置
        }
    }
    return mx;
}
