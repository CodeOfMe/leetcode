// 34. Find First and Last Position of Element in Sorted Array
#include "common.h"

// bisect_left：第一个 >= target 的位置
static int bisect_left(int* nums, int n, int target) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] < target) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

// bisect_right：第一个 > target 的位置
static int bisect_right(int* nums, int n, int target) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] <= target) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

int* searchRange(int* nums, int numsSize, int target, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * 2);
    *returnSize = 2;
    int l = bisect_left(nums, numsSize, target);
    int r = bisect_right(nums, numsSize, target) - 1;
    if (0 <= l && l <= r) { res[0] = l; res[1] = r; }
    else { res[0] = -1; res[1] = -1; }
    return res;
}
