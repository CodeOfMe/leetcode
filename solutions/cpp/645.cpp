// 645. Set Mismatch
#include "common.h"

class Solution {
public:
    // 统计次数，出现 2 次的是重复值，1..n 中次数为 0 的是缺失值
    vector<int> findErrorNums(vector<int>& nums) {
        vector<int> cnt(nums.size() + 1, 0);
        for (int v : nums) cnt[v]++;
        int dup = -1, miss = -1;
        for (int i = 1; i <= (int)nums.size(); i++) {
            if (cnt[i] == 2) dup = i;
            if (cnt[i] == 0) miss = i;
        }
        return {dup, miss};
    }
};
