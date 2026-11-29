// 673. Number of Longest Increasing Subsequence
#include "common.h"
#include <array>
#include <tuple>
class Solution {
public:
    // dp[j] = {以 j 结尾的 LIS 长度, 该长度的数量}
    int findNumberOfLIS(vector<int>& nums) {
        int n = nums.size();
        if (n == 0) return 0;
        vector<array<int, 2>> dp(n, {1, 1});
        for (int i = 0; i < n - 1; i++)
            for (int j = i + 1; j < n; j++)
                if (nums[j] > nums[i]) {
                    if (dp[i][0] >= dp[j][0]) { dp[j][0] = dp[i][0] + 1; dp[j][1] = dp[i][1]; }
                    else if (dp[i][0] == dp[j][0] - 1) dp[j][1] += dp[i][1];
                }
        sort(dp.begin(), dp.end());               // 排序后统计最长长度
        int maxLen = dp.back()[0];
        long long total = 0;
        for (auto& d : dp) if (d[0] == maxLen) total += d[1];
        return (int)total;
    }
};
