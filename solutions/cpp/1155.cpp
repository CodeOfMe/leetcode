// 1155. Number of Dice Rolls With Target Sum
#include "common.h"
class Solution {
public:
    // dp[i][j] 表示用 i 个骰子凑出和 j 的方案数
    int numRollsToTarget(int d, int f, int target) {
        const long long mod = 1000000007LL;
        vector<vector<long long>> dp(d + 1, vector<long long>(target + 1, 0));
        dp[0][0] = 1;  // 0 个骰子得到和 0 的唯一方案
        for (int num_dice = 1; num_dice <= d; num_dice++) {
            for (int face = 1; face <= f; face++) {
                for (int sum_val = 0; sum_val + face <= target; sum_val++) {
                    dp[num_dice][sum_val + face] += dp[num_dice - 1][sum_val];
                    dp[num_dice][sum_val + face] %= mod;
                }
            }
        }
        return (int)dp[d][target];
    }
};
