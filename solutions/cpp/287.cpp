// 287. Find the Duplicate Number
#include "common.h"
class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        // 二分查找：统计落在 (mid, high] 区间内的元素个数，据此压缩区间
        int low = 0, high = (int)nums.size() - 1, mid;
        while (high - low > 1) {
            int count = 0;
            mid = (high + low) / 2;
            for (int k : nums)
                if (mid < k && k <= high) count++;
            if (count > high - mid)
                low = mid;
            else
                high = mid;
        }
        return high;
    }
};
