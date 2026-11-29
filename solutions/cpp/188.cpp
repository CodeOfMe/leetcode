// 188. Best Time to Buy and Sell Stock IV
#include "common.h"
class Solution {
public:
    // 若 k 不小于天数一半，正收益直接累加；否则 dp 优化为滚动数组
    int maxProfit(int k, vector<int>& prices) {
        int n = prices.size();
        if (k >= n / 2) {
            int s = 0;
            for (int i = 1; i < n; i++) if (prices[i] - prices[i - 1] > 0) s += prices[i] - prices[i - 1];
            return s;
        }
        const int NEG = INT_MIN / 2;
        vector<int> dp0(k + 1, 0), dp1(k + 1, NEG);
        for (int p : prices) {
            for (int i = 0; i <= k; i++) {
                if (i && dp1[i - 1] + p > dp0[i]) dp0[i] = dp1[i - 1] + p;
                if (dp0[i] - p > dp1[i]) dp1[i] = dp0[i] - p;
            }
        }
        return dp0[k];
    }
};
