// 494. Target Sum
#include "common.h"
class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        // 字典 {当前和: 方案数}，逐元素向 +/- 两个方向转移，最终取和为 0 的方案数。
        unordered_map<long long, long long> d;
        d[target] = 1;
        for (int x : nums) {
            unordered_map<long long, long long> nd;
            for (auto& [k, v] : d) {
                nd[k + x] += v;
                nd[k - x] += v;
            }
            d = nd;
        }
        return (int)d[0];
    }
};
