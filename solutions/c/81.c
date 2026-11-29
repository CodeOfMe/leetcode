// 81. Search in Rotated Sorted Array II
#include "common.h"

// 含重复元素的旋转有序数组二分查找。
// 先收缩 l/r 跳过相邻重复，再用三个布尔条件之和 == 2 判断 target 落在哪半边。
bool search(int* nums, int numsSize, int target) {
    int l = 0, r = numsSize - 1, n = numsSize;
    while (l <= r) {
        while (l + 1 < n && nums[l + 1] == nums[l]) l++;
        while (r > 0 && nums[r] == nums[r - 1]) r--;
        int mid = (l + r) / 2;
        if (nums[mid] == target) return true;
        // sum((target<nums[l]) + (nums[l]<=nums[mid]) + (nums[mid]<target)) == 2
        int s = (target < nums[l]) + (nums[l] <= nums[mid]) + (nums[mid] < target);
        if (s == 2) {
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    return false;
}
