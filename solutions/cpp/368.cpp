// 368. Largest Divisible Subset
#include "common.h"
class Solution {
public:
    // dp[i] 保存以 nums[i] 结尾的最大可整除子集（nums 已升序排序）。
    // 双重循环枚举 i<j，若 dp[j] 末尾能被 dp[i] 末尾整除且 dp[i] 更长，则接上 dp[j] 末尾。
    vector<int> largestDivisibleSubset(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        vector<vector<int>> dp(n);
        for (int i = 0; i < n; i++) dp[i] = {nums[i]};

        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                if (dp[j].back() % dp[i].back() == 0 && dp[i].size() >= dp[j].size()) {
                    vector<int> nxt = dp[i];
                    nxt.push_back(dp[j].back());
                    dp[j] = nxt;
                }
            }
        }

        if (dp.empty()) return {};
        // 取最长的子集（Python 用稳定排序按长度取最后一个）
        int best = 0;
        for (int i = 1; i < n; i++)
            if (dp[i].size() > dp[best].size()) best = i;
        return dp[best];
    }
};
