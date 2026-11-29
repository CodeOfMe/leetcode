// 162. Find Peak Element
#include "common.h"

int findPeakElement(int* nums, int numsSize) {
    // 初始化左右指针和数组长度
    int l = 0, r = numsSize - 1, n = numsSize;

    // 使用二分查找进行优化
    while (l <= r) {
        int mid = (l + r) / 2;
        // 处理边界情况，越界视作负无穷
        long long pre = (mid == 0) ? LLONG_MIN : nums[mid - 1];
        long long after = (mid == n - 1) ? LLONG_MIN : nums[mid + 1];

        // 当前元素为峰值返回其索引
        if (pre < nums[mid] && nums[mid] > after) return mid;
        // 根据比较结果调整左右指针位置
        else if (pre > nums[mid]) r = mid - 1;
        else l = mid + 1;
    }
    return -1;
}
