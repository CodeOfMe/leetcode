// 322. 零钱兑换
#include "common.h"

// 零钱兑换：dp[i] 表示凑成金额 i 所需的最少硬币数，凑不出为正无穷
int coinChange(int* coins, int coinsSize, int amount) {
    const int INF = 0x3f3f3f3f; // 用一个足够大的数代替正无穷
    int* dp = (int*)malloc(sizeof(int) * (amount + 1));
    dp[0] = 0;
    // 初始化 1..amount 为正无穷
    for (int i = 1; i <= amount; i++) dp[i] = INF;

    // 依次计算每个金额的最小硬币数
    for (int i = 1; i <= amount; i++) {
        for (int j = 0; j < coinsSize; j++) {
            int c = coins[j];
            if (i - c >= 0 && dp[i - c] + 1 < dp[i]) {
                dp[i] = dp[i - c] + 1;
            }
        }
    }

    int ans = (dp[amount] != INF) ? dp[amount] : -1; // 仍为无穷表示无法构成
    free(dp);
    return ans;
}
