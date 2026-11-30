// 53. Maximum Subarray
#include "common.h"
class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        // sm 累计和，mn 最小前缀和，mx 最大子数组和
        int sm = 0, mn = 0, mx = INT_MIN;
        for (int num : nums) {
            sm += num;
            mx = max(mx, sm - mn);
            mn = min(mn, sm);
        }
        return mx;
    }
};
