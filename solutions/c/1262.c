// 1262. Greatest Sum Divisible by Three
#include "common.h"

// dp[i] 为当前选取若干数之和 mod 3 == i 的最大和；逐数转移
int maxSumDivThree(int* nums, int numsSize) {
    const int NEG = -1000000000;
    int dp[3] = {0, NEG, NEG};
    for (int k = 0; k < numsSize; k++) {
        int num = nums[k];
        int ndp[3];
        for (int i = 0; i < 3; i++) {
            int prev = dp[((i - num) % 3 + 3) % 3];
            int cand = prev + num;
            ndp[i] = dp[i] > cand ? dp[i] : cand;
        }
        dp[0] = ndp[0]; dp[1] = ndp[1]; dp[2] = ndp[2];
    }
    return dp[0];
}
