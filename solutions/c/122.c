// 122. Best Time to Buy and Sell Stock II
#include "common.h"

// 状态机：dp[0] 持有股票最大利润，dp[1] 未持有股票最大利润
int maxProfit(int* prices, int pricesSize) {
    // 初始：持有为负无穷，未持有为 0
    int dp0 = INT_MIN, dp1 = 0;
    for (int i = 0; i < pricesSize; i++) {
        int p = prices[i];
        int x = (dp1 - p > dp0) ? (dp1 - p) : dp0;   // 更新持有状态
        int y = (dp1 > dp0 + p) ? dp1 : (dp0 + p);   // 更新未持有状态
        dp0 = x; dp1 = y;
    }
    return dp1;                // 最后一天不持有股票的最大利润
}
