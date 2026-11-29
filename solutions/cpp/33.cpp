// 33. Search in Rotated Sorted Array
#include "common.h"
class Solution {
public:
    // 二分查找，用三个条件的真值个数决定搜索方向（忠实还原 Python 写法）
    int search(vector<int>& nums, int target) {
        int l = 0, r = (int)nums.size() - 1;
        while (l <= r) {
            int mid = (l + r) / 2;
            if (nums[mid] == target) return mid;

            // (target<nums[l]) + (nums[l]<=nums[mid]) + (nums[mid]<target) 为真的个数
            int cnt = 0;
            if (target < nums[l]) cnt++;
            if (nums[l] <= nums[mid]) cnt++;
            if (nums[mid] < target) cnt++;

            if (cnt == 2) l = mid + 1;
            else r = mid - 1;
        }
        return -1;
    }
};
