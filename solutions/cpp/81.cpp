// 81. Search in Rotated Sorted Array II
#include "common.h"
class Solution {
public:
    // 含重复元素的旋转有序数组二分查找。
    bool search(vector<int>& nums, int target) {
        int l = 0, r = (int)nums.size() - 1, n = (int)nums.size();
        while (l <= r) {
            while (l + 1 < n && nums[l + 1] == nums[l]) l++;
            while (r > 0 && nums[r] == nums[r - 1]) r--;
            int mid = (l + r) / 2;
            if (nums[mid] == target) return true;
            int s = (target < nums[l]) + (nums[l] <= nums[mid]) + (nums[mid] < target);
            if (s == 2) {
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        return false;
    }
};
