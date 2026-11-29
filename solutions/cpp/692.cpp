// 692. Top K Frequent Words
#include "common.h"
class Solution {
public:
    // 统计词频后按 (-频率, 字典序) 排序，取前 k 个
    vector<string> topKFrequent(vector<string>& words, int k) {
        unordered_map<string, int> cnt;
        for (const string& w : words) cnt[w]++;
        vector<pair<string, int>> items(cnt.begin(), cnt.end());
        sort(items.begin(), items.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
            if (a.second != b.second) return a.second > b.second;
            return a.first < b.first;
        });
        vector<string> res;
        for (int i = 0; i < k; i++) res.push_back(items[i].first);
        return res;
    }
};
