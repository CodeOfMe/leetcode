// 983. Minimum Cost For Tickets
#include "common.h"
class Solution {
public:
    int mincostTickets(vector<int>& days, vector<int>& costs) {
        unordered_set<int> daySet(days.begin(), days.end());
        int last = days.back();
        vector<int> dp(366, 0);
        for (int i = 1; i <= last; i++) {
            if (!daySet.count(i)) {
                dp[i] = dp[i - 1];  // 非旅行日继承前一天
            } else {
                dp[i] = min({dp[i - 1] + costs[0],
                             dp[max(0, i - 7)] + costs[1],
                             dp[max(0, i - 30)] + costs[2]});
            }
        }
        return dp[last];
    }
};
