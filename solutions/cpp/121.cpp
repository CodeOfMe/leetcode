// 121. Best Time to Buy and Sell Stock
#include "common.h"
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int best = 0, lowest = INT_MAX;
        for (int p : prices) {
            if (p < lowest) lowest = p;
            else best = max(best, p - lowest);
        }
        return best;
    }
};
