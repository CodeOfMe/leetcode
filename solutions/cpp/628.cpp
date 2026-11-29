// 628. Maximum Product of Three Numbers
#include "common.h"
class Solution {
public:
    int maximumProduct(vector<int>& nums) {
        // 对数字列表进行排序，以方便获取最大值和最小值
        sort(nums.begin(), nums.end());
        int n = (int)nums.size();
        // 计算最后三个数的乘积 和 第一个数与前两个最小数的乘积 的最大值
        return max(nums[n - 1] * nums[n - 2] * nums[n - 3],
                   nums[0] * nums[1] * nums[n - 1]);
    }
};
