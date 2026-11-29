// 673. Number of Longest Increasing Subsequence
#include "common.h"

// 动态规划：dp[j][0] 为以 j 结尾的 LIS 长度，dp[j][1] 为该长度的 LIS 数量。
static int cmpRow(const void* a, const void* b) {
    const int* x = *(const int**)a;
    const int* y = *(const int**)b;
    if (x[0] != y[0]) return x[0] - y[0];
    return x[1] - y[1];
}

int findNumberOfLIS(int* nums, int numsSize) {
    if (numsSize == 0) return 0;
    int** dp = (int**)malloc(sizeof(int*) * numsSize);
    for (int i = 0; i < numsSize; i++) {
        dp[i] = (int*)malloc(sizeof(int) * 2);
        dp[i][0] = 1; dp[i][1] = 1;       // 初始化每个位置长度/数量均为 1
    }
    for (int i = 0; i < numsSize - 1; i++) {
        for (int j = i + 1; j < numsSize; j++) {
            if (nums[j] > nums[i]) {
                if (dp[i][0] >= dp[j][0]) {
                    dp[j][0] = dp[i][0] + 1;   // 延长，长度+1，数量继承 i
                    dp[j][1] = dp[i][1];
                } else if (dp[i][0] == dp[j][0] - 1) {
                    dp[j][1] += dp[i][1];      // 等长，累加数量
                }
            }
        }
    }
    qsort(dp, numsSize, sizeof(int*), cmpRow);   // 按长度、数量排序
    int maxLen = dp[numsSize - 1][0];
    long long total = 0;                          // 累加所有最长长度的数量
    for (int i = 0; i < numsSize; i++)
        if (dp[i][0] == maxLen) total += dp[i][1];
    for (int i = 0; i < numsSize; i++) free(dp[i]);
    free(dp);
    return (int)total;
}
