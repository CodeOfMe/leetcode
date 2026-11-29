// 745. Prefix and Suffix Search
#include "common.h"
class WordFilter {
    // 前缀 -> 单词集合，后缀 -> 单词集合，单词 -> 索引
    unordered_map<string, unordered_set<string>> prefixes, suffixes;
    unordered_map<string, int> index_map;
public:
    WordFilter(vector<string>& words) {
        for (int i = 0; i < (int)words.size(); i++) {
            const string& w = words[i];
            index_map[w] = i;                       // 记录每个单词的索引
            prefixes[""].insert(w);                 // 空前缀/后缀
            suffixes[""].insert(w);
            for (int k = 1; k <= (int)w.size(); k++) {
                prefixes[w.substr(0, k)].insert(w);          // 每个前缀
                suffixes[w.substr(w.size() - k)].insert(w);  // 每个后缀
            }
        }
    }

    int f(string prefix, string suffix) {
        // 取前缀集合与后缀集合的交集，返回其中最大的索引（无则 -1）
        auto& ps = prefixes[prefix];
        auto& ss = suffixes[suffix];
        int best = -1;
        for (const string& c : ps)
            if (ss.count(c)) best = max(best, index_map[c]);
        return best;
    }
};
