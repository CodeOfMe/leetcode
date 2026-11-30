// 416. Partition Equal Subset Sum
#include "common.h"

class Solution {
public:
    // 判断能否把 nums 分成两个和相等的子集：等价于能否选出若干数凑出总和的一半（0/1 背包）。
    bool canPartition(vector<int>& nums) {
        int sm = accumulate(nums.begin(), nums.end(), 0);  // 计算总和
        if (sm % 2) return false;                          // 总和为奇数无法平分
        sm /= 2;                                           // 目标和为总和的一半

        vector<bool> dp(sm + 1, false);                    // 动态规划数组
        dp[0] = true;                                      // 空集合的和为 0

        for (int num : nums)
            for (int j = sm; j >= num; j--)                // 从大到小遍历，避免重复使用同一数
                dp[j] = dp[j] || dp[j - num];
        return dp[sm];                                     // 能否达到目标和
    }
};
