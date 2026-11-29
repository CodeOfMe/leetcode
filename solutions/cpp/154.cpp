// 154. Find Minimum in Rotated Sorted Array II
#include "common.h"

class Solution {
public:
    // 寻找旋转排序数组中的最小值（含重复元素）
    int findMin(vector<int>& nums) {
        int l = 0, r = (int)nums.size() - 1;
        int res = nums.empty() ? INT_MAX : nums[0];
        while (l <= r) {
            // 去除重复的左边界
            while (l < r && nums[l] == nums[l + 1]) l++;
            // 去除重复的右边界
            while (l < r && nums[r] == nums[r - 1]) r--;

            int mid = (l + r) / 2;
            if (nums[mid] >= nums[0]) {
                l = mid + 1;
            } else {
                r = mid - 1;
                res = std::min(res, nums[mid]);
            }
        }
        return res;
    }
};
