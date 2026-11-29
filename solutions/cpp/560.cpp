// 560. Subarray Sum Equals K
#include "common.h"
class Solution {
public:
    // 前缀和 + 哈希计数：统计 sm - k 出现过的次数即为满足条件的子数组数
    int subarraySum(vector<int>& nums, int k) {
        unordered_map<int, int> sums;
        int res = 0, sm = 0;
        for (int i = 0; i < (int)nums.size(); i++) {
            sums[sm]++;            // 记录当前前缀和出现次数
            sm += nums[i];         // 更新前缀和
            auto it = sums.find(sm - k);
            if (it != sums.end()) res += it->second;
        }
        return res;
    }
};
