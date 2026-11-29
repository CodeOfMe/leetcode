// 213. House Robber II
#include "common.h"

class Solution {
    // 对一段线性房屋做"打家劫舍"DP（原地修改传入副本）。
    int dp(vector<int> nums) {
        if (nums.size() <= 2) {
            int mx = 0;
            for (int v : nums) mx = max(mx, v);
            return mx;
        }
        nums[2] += nums[0];
        for (int i = 3; i < (int)nums.size(); i++)
            nums[i] += max(nums[i - 2], nums[i - 3]);
        return max(nums[nums.size() - 1], nums[nums.size() - 2]);
    }
public:
    int rob(vector<int>& nums) {
        if (nums.size() == 1) return nums[0];
        vector<int> a(nums.begin(), nums.end() - 1);
        vector<int> b(nums.begin() + 1, nums.end());
        return max(dp(a), dp(b));
    }
};
