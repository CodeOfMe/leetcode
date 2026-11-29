// 713. Subarray Product Less Than K
#include "common.h"
class Solution {
public:
    int numSubarrayProductLessThanK(vector<int>& nums, int k) {
        long long l = 0, res = 0, cur = 1;   // 左边界、结果计数、当前累积乘积
        for (long long i = 0; i < nums.size(); i++) {
            cur *= nums[i];   // 加入当前元素
            while (cur >= k && l < i) {   // 乘积过大则收缩左边界
                cur /= nums[l];
                l++;
            }
            if (cur < k) res += i - l + 1;
        }
        return (int)res;
    }
};
