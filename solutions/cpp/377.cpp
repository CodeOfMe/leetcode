// 377. Combination Sum IV
#include "common.h"
class Solution {
public:
    // 组合总数：dp[s] 表示和为 s 的组合数（考虑顺序），等价于 Python 的记忆化 dfs(0)
    int combinationSum4(vector<int>& nums, int target) {
        vector<unsigned int> dp(target + 1, 0);
        dp[0] = 1;
        for (int s = 1; s <= target; s++) {
            unsigned int cnt = 0;
            for (int num : nums)
                if (num <= s) cnt += dp[s - num];
            dp[s] = cnt;
        }
        return (int)dp[target];
    }
};
