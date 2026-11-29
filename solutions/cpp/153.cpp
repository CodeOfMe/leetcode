// 153. Find Minimum in Rotated Sorted Array
#include "common.h"

class Solution {
public:
    // 返回数组中的最小值
    int findMin(vector<int>& nums) {
        return *min_element(nums.begin(), nums.end());
    }
};
