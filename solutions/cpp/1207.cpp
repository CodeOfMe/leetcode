// 1207. Unique Number of Occurrences
#include "common.h"
class Solution {
public:
    // 统计每个数字出现次数，再检查这些次数是否唯一
    bool uniqueOccurrences(vector<int>& arr) {
        unordered_map<int, int> cnt;
        for (int x : arr) cnt[x]++;
        unordered_set<int> seen;
        for (auto& [k, v] : cnt)
            if (!seen.insert(v).second) return false; // 次数重复
        return true;
    }
};
