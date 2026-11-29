// 518. Coin Change II
#include "common.h"
class Solution {
public:
    // 凑零钱方案数（组合，不计顺序）。dp[i] 表示凑出金额 i 的方案数。
    // 外层枚举硬币，内层从小到大更新，保证每种硬币可重复使用且不重复计数组合。
    int change(int amount, vector<int>& coins) {
        vector<int> dp(amount + 1, 0);
        dp[0] = 1;   // 凑出 0 的方案数为 1（什么都不选）
        for (int coin : coins)
            for (int i = coin; i <= amount; i++)
                dp[i] += dp[i - coin];
        return dp[amount];
    }
};
