// 34. Find First and Last Position of Element in Sorted Array
#include "common.h"
class Solution {
public:
    // 用 lower_bound/upper_bound 确定左右边界
    vector<int> searchRange(vector<int>& nums, int target) {
        int l = (int)(lower_bound(nums.begin(), nums.end(), target) - nums.begin());
        int r = (int)(upper_bound(nums.begin(), nums.end(), target) - nums.begin()) - 1;
        if (0 <= l && l <= r) return {l, r};
        return {-1, -1};
    }
};
