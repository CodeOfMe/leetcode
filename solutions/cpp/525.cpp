// 525. Contiguous Array
#include "common.h"
class Solution {
public:
    // 在只含 0 和 1 的数组里，找含相同数量 0 和 1 的最长连续子数组。
    // 把 0 记为 -1、1 记为 +1，前缀和相同的两处之间 0/1 数量相等。
    int findMaxLength(vector<int>& nums) {
        unordered_map<int, int> ind{{0, -1}};   // 前缀和 -> 首次出现的下标
        int res = 0, sm = 0;
        for (int i = 0; i < (int)nums.size(); i++) {
            sm += nums[i] == 1 ? 1 : -1;   // 遇到 1 加 1，遇到 0 减 1
            auto it = ind.find(sm);
            if (it != ind.end())
                res = max(res, i - it->second);
            else
                ind[sm] = i;
        }
        return res;
    }
};
