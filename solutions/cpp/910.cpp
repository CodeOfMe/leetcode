// 910. Smallest Range II
#include "common.h"

class Solution {
public:
    int smallestRangeII(vector<int>& nums, int k) {
        // 排序后枚举分割点：小的加 K，大的减 K，使极差最小
        sort(nums.begin(), nums.end());
        int n = (int)nums.size();
        int min_range = nums[n - 1] - nums[0];
        for (int i = 0; i < n - 1; i++) {
            int max_val = max(nums[n - 1] - k, nums[i] + k);
            int min_val = min(nums[0] + k, nums[i + 1] - k);
            min_range = min(min_range, max_val - min_val);
        }
        return min_range;
    }
};
