// 128. Longest Consecutive Sequence
#include "common.h"

class Solution {
public:
    // 用 unordered_set 去重，仅从每段起点向后延伸，O(n)
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> items(nums.begin(), nums.end());
        int res = 0;
        for (int num : items) {
            // num-1 不在集合中，说明 num 是某段连续序列的起点
            if (!items.count(num - 1)) {
                int cur = 1;
                while (items.count(num + 1)) { num++; cur++; }
                if (cur > res) res = cur;
            }
        }
        return res;
    }
};
