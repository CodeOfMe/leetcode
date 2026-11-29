// 35. Search Insert Position
#include "common.h"
class Solution {
public:
    // 用 lower_bound 找到 target 应插入的位置，保持序列有序
    int searchInsert(vector<int>& nums, int target) {
        return (int)(lower_bound(nums.begin(), nums.end(), target) - nums.begin());
    }
};
