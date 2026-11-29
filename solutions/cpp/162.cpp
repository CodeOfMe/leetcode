// 162. Find Peak Element
#include "common.h"

class Solution {
public:
    // 二分查找峰值：边界视为负无穷
    int findPeakElement(vector<int>& nums) {
        int l = 0, r = (int)nums.size() - 1, n = (int)nums.size();
        while (l <= r) {
            int mid = (l + r) / 2;
            // 处理边界，越界处取负无穷
            long long pre = (mid == 0) ? LLONG_MIN : nums[mid - 1];
            long long after = (mid == n - 1) ? LLONG_MIN : nums[mid + 1];

            if (pre < nums[mid] && nums[mid] > after) return mid;
            else if (pre > nums[mid]) r = mid - 1;
            else l = mid + 1;
        }
        return -1;
    }
};
