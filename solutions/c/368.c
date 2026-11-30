// 368. Largest Divisible Subset
#include "common.h"

// dp[i] 保存以 nums[i] 结尾的最大可整除子集（nums 已升序排序）。
// 双重循环枚举 i<j，若 nums[j] 能被 nums[i] 整除且 dp[i] 更长，则把 dp[i] 接上 nums[j]。
int* largestDivisibleSubset(int* nums, int numsSize, int* returnSize) {
    *returnSize = 0;
    if (numsSize == 0) return NULL;

    // 排序，保证后续判断整除关系正确
    for (int i = 0; i < numsSize; i++)
        for (int j = i + 1; j < numsSize; j++)
            if (nums[j] < nums[i]) { int t = nums[i]; nums[i] = nums[j]; nums[j] = t; }

    int n = numsSize;
    // 每个 dp[i] 用一个动态数组保存子集元素
    int** dp = (int**)malloc(sizeof(int*) * n);
    int* len = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) {
        dp[i] = (int*)malloc(sizeof(int) * n);
        dp[i][0] = nums[i];
        len[i] = 1;
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            // dp[j] 最后一个元素能被 dp[i] 最后一个元素整除，且 dp[i] 不短于 dp[j]
            if (dp[j][len[j] - 1] % dp[i][len[i] - 1] == 0 && len[i] >= len[j]) {
                // dp[j] = dp[i] + [dp[j] 的最后一个元素]
                int last = dp[j][len[j] - 1];
                for (int k = 0; k < len[i]; k++) dp[j][k] = dp[i][k];
                dp[j][len[i]] = last;
                len[j] = len[i] + 1;
            }
        }
    }

    // 找最长的子集（Python 用稳定排序取最后一个，这里取最长者）
    int best = 0;
    for (int i = 1; i < n; i++)
        if (len[i] > len[best]) best = i;

    int* res = (int*)malloc(sizeof(int) * len[best]);
    for (int k = 0; k < len[best]; k++) res[k] = dp[best][k];
    *returnSize = len[best];

    for (int i = 0; i < n; i++) free(dp[i]);
    free(dp); free(len);
    return res;
}
