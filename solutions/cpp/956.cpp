// 956. Tallest Billboard
#include "common.h"
class Solution {
public:
    int tallestBillboard(vector<int>& rods) {
        unordered_map<int, int> dp{{0, 0}};      // 差值 d -> 较高一侧高度
        for (int x : rods) {
            auto temp = dp;                       // 快照遍历
            for (auto& pr : temp) {
                int d = pr.first, h = pr.second;
                dp[d + x] = max(dp[d + x], h);    // 同侧叠加
                int d2 = abs(d - x);
                dp[d2] = max(dp[d2], h + min(d, x)); // 短侧+x
            }
        }
        return dp[0];
    }
};
