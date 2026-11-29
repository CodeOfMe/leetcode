// 747. Largest Number At Least Twice of Others
#include "common.h"
class Solution {
public:
    int dominantIndex(vector<int>& nums) {
        // 找最大值 mx 及其索引
        int mx = nums[0], idx = 0;
        for (int i = 1; i < (int)nums.size(); i++)
            if (nums[i] > mx) { mx = nums[i]; idx = i; }
        // 检查其余元素是否都 <= mx/2（用 num*2 <= mx 避免整除）
        for (int x : nums)
            if (x < mx && (long long)x * 2 > mx) return -1;
        return idx;
    }
};
