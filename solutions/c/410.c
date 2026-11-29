// 410. Split Largest Sum of an Array
#include "common.h"

// 验证在最大子数组和不超过 mid 的前提下，分割数是否小于 m
static bool valid(long long mid, int* nums, int n, int m) {
    long long cnt = 0, sm = 0;
    for (int i = 0; i < n; i++) {
        sm += nums[i];
        if (sm > mid) {
            cnt += 1;
            if (cnt >= m) return false;
            sm = nums[i];
        }
    }
    return true;
}

// 二分查找最小的最大子数组和
int splitArray(int* nums, int numsSize, int m) {
    long long mx = 0, sum = 0;
    for (int i = 0; i < numsSize; i++) {
        if (nums[i] > mx) mx = nums[i];
        sum += nums[i];
    }
    long long l = mx, h = sum;
    while (l < h) {
        long long mid = (l + h) / 2;
        if (valid(mid, nums, numsSize, m)) h = mid;
        else l = mid + 1;
    }
    return (int)l;
}
