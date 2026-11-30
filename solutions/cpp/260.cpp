// 260. Single Number III
#include "common.h"
class Solution {
public:
    // 统计每个元素出现次数，返回只出现一次的两个数（按首次出现顺序，与 Counter 一致）
    vector<int> singleNumber(vector<int>& nums) {
        unordered_map<int, int> cnt;
        vector<int> order;  // 记录首次出现顺序
        for (int x : nums) {
            if (cnt.find(x) == cnt.end()) order.push_back(x);
            cnt[x]++;
        }
        vector<int> res;
        for (int x : order)
            if (cnt[x] == 1) res.push_back(x);
        return res;
    }
};
