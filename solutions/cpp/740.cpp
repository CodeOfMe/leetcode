// 740. Delete and Earn
#include "common.h"
class Solution {
public:
    int deleteAndEarn(vector<int>& nums) {
        // cnt 统计每个数字出现次数；dp/maxs 是动态规划数组
        unordered_map<int, int> cnt;
        for (int x : nums) cnt[x]++;

        // 去重并排序
        vector<int> uniq = nums;
        sort(uniq.begin(), uniq.end());
        uniq.erase(unique(uniq.begin(), uniq.end()), uniq.end());
        nums = uniq;

        int n = nums.size();
        if (n < 2) {
            // 数字少于两个，直接返回第一个数的累积值
            return n == 0 ? 0 : nums[0] * cnt[nums[0]];
        }

        vector<int> dp(n, 0), maxs(n, 0);
        for (int i = 0; i < n; i++) {
            dp[i] = nums[i] * cnt[nums[i]];  // 当前数字累积值
            if (i >= 2) {
                if (nums[i - 1] < nums[i] - 1) {  // 不相邻，可累加到 i-1
                    dp[i] += maxs[i - 1];
                } else {
                    dp[i] += maxs[i - 2];
                }
                maxs[i] = max(dp[i], maxs[i - 1]);  // 更新前缀最大值
            } else if (i >= 1) {
                if (nums[i - 1] < nums[i] - 1) {
                    dp[i] += dp[i - 1];
                }
                maxs[i] = max(dp[i], dp[i - 1]);
            } else {
                maxs[i] = dp[i];  // 初始化第一个位置
            }
        }
        return max(dp[n - 1], dp[n - 2]);
    }
};
