// 1128. Number of Equivalent Domino Pairs
#include "common.h"
class Solution {
public:
    int numEquivDominoPairs(vector<vector<int>>& dominoes) {
        unordered_map<int, int> count; // 排序后的骨牌 -> 出现次数
        for (auto& d : dominoes) {
            int a = min(d[0], d[1]), b = max(d[0], d[1]);
            count[a * 10 + b]++;
        }
        int res = 0;
        for (auto& [_, v] : count) res += v * (v - 1) / 2; // 组合数 C(v,2)
        return res;
    }
};
