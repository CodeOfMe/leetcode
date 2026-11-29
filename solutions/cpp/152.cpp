// 152. Maximum Product Subarray
#include "common.h"

class Solution {
public:
    // 动态规划：同时维护以当前元素结尾的最大/最小乘积
    // （最小值可能因乘以负数翻转为最大值）
    int maxProduct(vector<int>& nums) {
        int res = nums[0];
        int curMax = nums[0];
        int curMin = nums[0];
        for (int i = 1; i < (int)nums.size(); i++) {
            int num = nums[i];
            if (num < 0) {
                // 遇到负数交换最大最小，便于继续递推
                std::swap(curMax, curMin);
            }
            curMax = std::max(num, curMax * num);
            curMin = std::min(num, curMin * num);
            res = std::max(res, curMax);
        }
        return res;
    }
};
