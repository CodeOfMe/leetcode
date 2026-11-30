// 451. Sort Characters By Frequency
#include "common.h"
class Solution {
public:
    // 统计每个字符频率，按频率降序重排
    string frequencySort(string s) {
        unordered_map<char, int> cnt;
        for (char c : s) cnt[c]++;
        vector<pair<char,int>> items(cnt.begin(), cnt.end());
        sort(items.begin(), items.end(), [](const auto& a, const auto& b) {
            return a.second > b.second;
        });
        string res;
        for (auto& [k, v] : items) res += string(v, k);
        return res;
    }
};
