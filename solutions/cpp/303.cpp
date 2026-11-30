// 303. Range Sum Query - Immutable
#include "common.h"

class NumArray {
public:
    // 前缀和：构造时原地累加，sumRange 做差 O(1)。
    vector<int> nums;

    NumArray(vector<int>& nums) : nums(nums) {
        for (int i = 1; i < (int)nums.size(); i++)
            this->nums[i] += this->nums[i - 1];
    }

    int sumRange(int i, int j) {
        return i ? nums[j] - nums[i - 1] : nums[j];
    }
};
