// 1155. Number of Dice Rolls With Target Sum
#include "common.h"

// 三维等价压缩为两层：dp[i][j] 表示用 i 个骰子得到和为 j 的方法数
int numRollsToTarget(int d, int f, int target) {
    const long long mod = 1000000007LL;
    // dp[i][j]：用 i 个骰子凑出和 j 的方案数
    long long* dp = (long long*)calloc((size_t)(d + 1) * (target + 1), sizeof(long long));
#define DP(i, j) dp[(size_t)(i) * (target + 1) + (j)]
    DP(0, 0) = 1;  // 0 个骰子得到和 0 的唯一方案
    for (int num_dice = 1; num_dice <= d; num_dice++) {
        for (int face = 1; face <= f; face++) {
            for (int sum_val = 0; sum_val + face <= target; sum_val++) {
                DP(num_dice, sum_val + face) += DP(num_dice - 1, sum_val);
                DP(num_dice, sum_val + face) %= mod;
            }
        }
    }
    int ans = (int)DP(d, target);
#undef DP
    free(dp);
    return ans;
}
