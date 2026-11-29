// 154. Find Minimum in Rotated Sorted Array II
#include "common.h"

int findMin(int* nums, int numsSize) {
    // 寻找旋转排序数组中的最小值：数组部分元素被旋转，需要找到最小值。
    int l = 0, r = numsSize - 1;
    int res = numsSize ? nums[0] : INT_MAX;

    while (l <= r) {
        // 去除重复的左边界
        while (l < r && nums[l] == nums[l + 1]) {
            l += 1;
        }
        // 去除重复的右边界
        while (l < r && nums[r] == nums[r - 1]) {
            r -= 1;
        }

        int mid = (l + r) / 2;
        if (nums[mid] >= nums[0]) {
            l = mid + 1;
        } else {
            r = mid - 1;
            if (nums[mid] < res) res = nums[mid];
        }
    }
    return res;
}
