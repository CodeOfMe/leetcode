// 287. Find the Duplicate Number
#include "common.h"

// 二分查找：统计落在 (mid, high] 区间内的元素个数，据此压缩区间
int findDuplicate(int* nums, int numsSize) {
    int low = 0, high = numsSize - 1, mid;
    while (high - low > 1) {
        int count = 0;
        mid = (high + low) / 2;
        for (int i = 0; i < numsSize; i++)
            if (mid < nums[i] && nums[i] <= high) count++;
        if (count > high - mid)
            low = mid;
        else
            high = mid;
    }
    return high;
}
