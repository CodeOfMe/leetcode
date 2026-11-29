// 53. Maximum Subarray
#include "common.h"

int maxSubArray(int* nums, int numsSize) {
    // sm 累计和，mn 最小前缀和，mx 最大子数组和
    int sm = 0, mn = 0, mx = INT_MIN;
    for (int i = 0; i < numsSize; i++) {
        sm += nums[i];
        int cand = sm - mn;
        if (cand > mx) mx = cand;
        if (sm < mn) mn = sm;
    }
    return mx;
}
