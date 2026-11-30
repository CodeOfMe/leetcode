// 322. 零钱兑换
#include "common.h"
class Solution {
public:
    // dp[i] 表示凑成金额 i 所需的最少硬币数，凑不出记为正无穷
    int coinChange(vector<int>& coins, int amount) {
        const int INF = 0x3f3f3f3f;
        vector<int> dp(amount + 1, INF);
        dp[0] = 0;
        // 依次计算每个金额的最小硬币数
        for (int i = 1; i <= amount; i++) {
            for (int c : coins) {
                if (i - c >= 0) dp[i] = min(dp[i], dp[i - c] + 1);
            }
        }
        // 仍为无穷表示无法构成目标金额，返回 -1
        return dp[amount] != INF ? dp[amount] : -1;
    }
};
