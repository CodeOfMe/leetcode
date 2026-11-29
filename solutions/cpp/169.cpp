// 169. Majority Element
#include "common.h"

class Solution {
public:
    // 统计每个数字出现次数，返回出现次数最多的数字（对应 Python 的 dict + max）。
    int majorityElement(vector<int>& nums) {
        unordered_map<int, int> cnt;
        int best = 0, bestCount = 0;
        for (int num : nums) {
            int c = ++cnt[num];
            // 只在严格更大时更新，复现 Python max 取首个达到最大计数的键
            if (c > bestCount) { bestCount = c; best = num; }
        }
        return best;
    }
};
