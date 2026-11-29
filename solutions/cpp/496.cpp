// 496. Next Greater Element I
#include "common.h"
class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        // 对 nums1 每个元素在 nums2 中定位后向右找第一个更大者，找不到记 -1。
        vector<int> out;
        for (int num : nums1) {
            out.push_back(-1);
            int pos = (int)(find(nums2.begin(), nums2.end(), num) - nums2.begin());
            for (int j = pos + 1; j < (int)nums2.size(); j++) {
                if (nums2[j] > num) { out.back() = nums2[j]; break; }
            }
        }
        return out;
    }
};
