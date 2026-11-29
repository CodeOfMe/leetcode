// 704. Binary Search
#include "common.h"
class Solution {
public:
    // 等价于 bisect_left 再判存在性：命中返回下标，否则 -1
    int search(vector<int>& nums, int target) {
        auto it = lower_bound(nums.begin(), nums.end(), target);
        if (it != nums.end() && *it == target) return it - nums.begin();
        return -1;
    }
};
