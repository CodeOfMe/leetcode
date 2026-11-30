// 453. Minimum Moves to Equal Array Elements
#include "common.h"
class Solution {
public:
    // 总和减去最小值的 n 倍即为解（用 long long 防溢出）
    int minMoves(vector<int>& nums) {
        long long sum = 0;
        int mn = nums[0];
        for (int x : nums) { sum += x; mn = min(mn, x); }
        return (int)(sum - (long long)mn * nums.size());
    }
};
