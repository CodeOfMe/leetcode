// 561. Array Partition I
#include "common.h"
class Solution {
public:
    // 排序后每对取较小者求和：即取排序后偶数下标元素之和
    int arrayPairSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int sum = 0;
        for (int i = 0; i < (int)nums.size(); i += 2) sum += nums[i];  // 每对中的较小者
        return sum;
    }
};
