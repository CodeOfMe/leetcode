// 209. Minimum Size Subarray Sum
#include "common.h"

int minSubArrayLen(int target, int* nums, int numsSize) {
    // 滑动窗口：l 左指针，res 结果，curr 当前子数组和。
    int l = 0, res = numsSize + 1, curr = 0;
    for (int r = 0; r < numsSize; r++) {
        curr += nums[r];
        while (curr >= target) {
            int len = r - l + 1;
            if (len < res) res = len;
            curr -= nums[l];
            l++;
        }
    }
    return res < numsSize + 1 ? res : 0;
}
