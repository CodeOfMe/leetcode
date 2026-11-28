// 377. Combination Sum IV
#include "common.h"

// 组合总数：dp[s] 表示和为 s 的组合数（考虑顺序）。
// 自底向上：dp[0]=1，对每个 s 累加所有 dp[s-num]。等价于 Python 的记忆化 dfs(0)。
int combinationSum4(int* nums, int numsSize, int target) {
    unsigned int dp[target + 1];
    dp[0] = 1;
    for (int s = 1; s <= target; s++) {
        unsigned int cnt = 0;
        for (int i = 0; i < numsSize; i++)
            if (nums[i] <= s) cnt += dp[s - nums[i]];
        dp[s] = cnt;
    }
    return (int)dp[target];
}
