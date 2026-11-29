// 16. 3Sum Closest
#include "common.h"

static int cmpInt16(const void* a, const void* b) {
    return (*(const int*)a) - (*(const int*)b);
}

int threeSumClosest(int* nums, int numsSize, int target) {
    // 排序后用双指针找最接近 target 的三数之和（忠实还原 Python）
    qsort(nums, numsSize, sizeof(int), cmpInt16);
    int res = 0, diff = INT_MAX;  // diff 初始为“无穷大”
    for (int i = 0; i < numsSize; i++) {
        if (i > 0 && nums[i] == nums[i - 1]) continue;  // 跳过重复元素
        int l = i + 1, r = numsSize - 1;
        while (l < r) {
            int sm = nums[i] + nums[l] + nums[r];
            int d = sm - target;
            if (d < 0) d = -d;                          // abs(sm - target)
            if (d < diff) { diff = d; res = sm; }
            if (sm < target) l++;
            else if (sm > target) r--;
            else return res;                            // 命中 target，直接返回
        }
    }
    return res;
}
