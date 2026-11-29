// 714. Best Time to Buy and Sell Stock with Transaction Fee
#include "common.h"
class Solution {
public:
    int maxProfit(vector<int>& prices, int fee) {
        // pre0 持有现金，pre1 持有股票；-inf 代表极小初始值
        double pre0 = 0, pre1 = -INFINITY;
        for (int x : prices) {
            double p = x;
            double p0 = pre1 + p - fee, p1 = pre0 - p;
            if (p0 > pre0) pre0 = p0;
            if (p1 > pre1) pre1 = p1;
        }
        return (int)pre0;
    }
};
