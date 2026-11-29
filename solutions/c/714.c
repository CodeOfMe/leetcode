// 714. Best Time to Buy and Sell Stock with Transaction Fee
#include "common.h"

int maxProfit(int* prices, int pricesSize, int fee) {
    // pre[0] 持有现金，pre[1] 持有股票；用极小值代表 Python 中的 -inf
    long long pre0 = 0, pre1 = -(long long)1e18;
    for (int i = 0; i < pricesSize; i++) {
        long long p = prices[i];
        long long p0 = pre1 + p - fee;   // 卖出并扣手续费
        long long p1 = pre0 - p;         // 买入
        if (p0 > pre0) pre0 = p0;
        if (p1 > pre1) pre1 = p1;
    }
    return (int)pre0;   // 最终持有现金
}
