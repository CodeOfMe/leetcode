// 189. Rotate Array
#include "common.h"
class Solution {
public:
    // 原地右旋 k 位（等价于 Python 的 nums[-n:]+nums[:-n]），用三次反转实现
    void rotate(vector<int>& nums, int k) {
        int n = k % nums.size();
        reverse(nums.begin(), nums.end());
        reverse(nums.begin(), nums.begin() + n);
        reverse(nums.begin() + n, nums.end());
    }
};
