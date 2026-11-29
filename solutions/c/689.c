// 689. Maximum Sum of 3 Non-Overlapping Subarrays
#include "common.h"

// 三个互不重叠长度为 k 的子数组，使总和最大，返回三个起始下标
// 用滑动窗口预先算出每个起点的子数组和，再从右往左维护"两个子数组"的最优，与 Python 思路一致
typedef struct { int sum, a, b; } Pair;

int* maxSumOfThreeSubarrays(int* nums, int numsSize, int k, int* returnSize) {
    int n = numsSize;
    int* single = (int*)malloc(sizeof(int) * n);
    Pair* dbl = (Pair*)malloc(sizeof(Pair) * n);
    int* res = (int*)malloc(sizeof(int) * 3);
    *returnSize = 3;

    int cur = 0;
    for (int i = 0; i < k - 1; i++) cur += nums[i];
    for (int i = k - 1; i < n; i++) {
        cur += nums[i];
        single[i - k + 1] = cur;
        cur -= nums[i - k + 1];
    }

    int bestSum = single[n - k], bestIdx = n - k; // cur = (n-k, single[n-k])
    for (int i = n - k; i >= 2 * k; i--) {
        if (single[i] >= bestSum) { bestSum = single[i]; bestIdx = i; }
        dbl[i - k].sum = bestSum + single[i - k];
        dbl[i - k].a = i - k;
        dbl[i - k].b = bestIdx;
    }

    int sa = dbl[n - 2 * k].a, sb = dbl[n - 2 * k].b, sc = dbl[n - 2 * k].sum; // cur = double[n-2k]
    int sm = 0, ra = 0, rb = 0, rc = 0;
    for (int i = n - 2 * k; i >= k; i--) {
        if (dbl[i].sum >= sc) { sc = dbl[i].sum; sa = dbl[i].a; sb = dbl[i].b; }
        if (single[i - k] + sc >= sm) {
            sm = single[i - k] + sc;
            ra = i - k; rb = sa; rc = sb;
        }
    }
    res[0] = ra; res[1] = rb; res[2] = rc;

    free(single); free(dbl);
    return res;
}
