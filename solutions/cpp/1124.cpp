// 1124. Longest Well-Performing Interval
#include "common.h"
class Solution {
public:
    int longestWPI(vector<int>& hours) {
        int res = 0, score = 0;
        unordered_map<int, int> seen; // 分数 -> 首次出现的索引
        for (int i = 0; i < (int)hours.size(); i++) {
            score += (hours[i] > 8) ? 1 : -1;
            if (score > 0) res = i + 1;
            if (!seen.count(score)) seen[score] = i; // setdefault
            auto it = seen.find(score - 1);
            if (it != seen.end()) res = max(res, i - it->second);
        }
        return res;
    }
};
