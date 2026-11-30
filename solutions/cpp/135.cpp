// 135. Candy
#include "common.h"
class Solution {
public:
    int candy(vector<int>& ratings) {
        int n = (int)ratings.size();
        // 初始化动态规划数组，每个孩子至少得到一颗糖
        vector<int> dp(n, 1);

        // 从前向后遍历
        for (int i = 1; i < n; i++) {
            // 如果当前孩子的评分比前一个高，糖果数为前一个 + 1
            if (ratings[i] > ratings[i - 1])
                dp[i] = dp[i - 1] + 1;
        }

        // 从后向前遍历
        for (int i = n - 2; i >= 0; i--) {
            // 当前比下一个高且糖果数不超过下一个，则重新分配
            if (ratings[i] > ratings[i + 1] && dp[i] <= dp[i + 1])
                dp[i] = dp[i + 1] + 1;
        }

        // 返回糖果总数
        long long s = 0;
        for (int v : dp) s += v;
        return (int)s;
    }
};
