// 674. Longest Continuous Increasing Subsequence
#include "common.h"
class Solution {
public:
    // 一次遍历，维护当前连续递增长度 curr 与全局最大 mx
    int findLengthOfLCIS(vector<int>& nums) {
        if (nums.empty()) return 0;
        int curr = 1, mx = 1;
        for (int i = 0; i + 1 < (int)nums.size(); i++) {
            if (nums[i + 1] > nums[i]) mx = max(mx, ++curr);
            else curr = 1;
        }
        return mx;
    }
};
