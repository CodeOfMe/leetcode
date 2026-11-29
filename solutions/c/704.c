// 704. Binary Search
#include "common.h"

// 二分查找：命中返回下标，否则返回 -1（等价于 bisect_left 再判存在性）
int search(int* nums, int numsSize, int target) {
    int lo = 0, hi = numsSize;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] < target) lo = mid + 1;
        else hi = mid;
    }
    return (lo < numsSize && nums[lo] == target) ? lo : -1;
}
