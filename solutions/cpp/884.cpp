// 884. Uncommon Words from Two Sentences
#include "common.h"
class Solution {
public:
    vector<string> uncommonFromSentences(string s1, string s2) {
        // 用计数器统计词频
        auto splitWords = [](const string& s) {
            vector<string> out;
            string w;
            for (char ch : s) {
                if (ch == ' ') { if (!w.empty()) out.push_back(w); w.clear(); }
                else w.push_back(ch);
            }
            if (!w.empty()) out.push_back(w);
            return out;
        };
        unordered_map<string, int> c1, c2;
        for (auto& w : splitWords(s1)) c1[w]++;
        for (auto& w : splitWords(s2)) c2[w]++;

        vector<string> res;
        // 只在 s1 出现一次且不在 s2 中
        for (auto& kv : c1)
            if (kv.second == 1 && c2.count(kv.first) == 0) res.push_back(kv.first);
        // 只在 s2 出现一次且不在 s1 中
        for (auto& kv : c2)
            if (kv.second == 1 && c1.count(kv.first) == 0) res.push_back(kv.first);
        return res;
    }
};
