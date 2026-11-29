// 188. Best Time to Buy and Sell Stock IV
#include "common.h"

// 若交易次数不小于天数一半，可在所有正收益日买卖，直接求和
// 否则 DP：dp[i][0] 表示完成 i 次交易后的最大利润，dp[i][1] 表示第 i 次买入后的最大余额（负）
int maxProfit(int k, int* prices, int pricesSize) {
    if (k >= pricesSize / 2) {
        int s = 0;
        for (int i = 1; i < pricesSize; i++) {
            int d = prices[i] - prices[i - 1];
            if (d > 0) s += d;
        }
        return s;
    }
    // 用 INT_MIN/2 近似 -inf，避免加法下溢
    int NEG = INT_MIN / 2;
    int* dp0 = (int*)malloc(sizeof(int) * (k + 1));
    int* dp1 = (int*)malloc(sizeof(int) * (k + 1));
    for (int i = 0; i <= k; i++) { dp0[i] = 0; dp1[i] = NEG; }
    for (int p = 0; p < pricesSize; p++) {
        int price = prices[p];
        for (int i = 0; i <= k; i++) {
            if (i && dp1[i - 1] + price > dp0[i]) dp0[i] = dp1[i - 1] + price;
            if (dp0[i] - price > dp1[i]) dp1[i] = dp0[i] - price;
        }
    }
    int res = dp0[k];
    free(dp0); free(dp1);
    return res;
}
