// 209. Minimum Size Subarray Sum
#include "common.h"

class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {
        // 滑动窗口：l 左指针，res 结果，curr 当前子数组和。
        int l = 0, res = nums.size() + 1, curr = 0;
        for (int r = 0; r < (int)nums.size(); r++) {
            curr += nums[r];
            while (curr >= target) {
                res = min(res, r - l + 1);
                curr -= nums[l++];
            }
        }
        return res < (int)nums.size() + 1 ? res : 0;
    }
};
