// 720. Longest Word in Dictionary
#include "common.h"
class Solution {
public:
    // 给定字符串列表，找出由列表中的有效前缀组成的最长字符串。
    // 按 (-长度, 字典序) 排序后，检查每个词的所有真前缀是否都在集合中。
    string longestWord(vector<string>& words) {
        unordered_set<string> word_set(words.begin(), words.end());
        sort(words.begin(), words.end(), [](const string& a, const string& b) {
            if (a.size() != b.size()) return a.size() > b.size(); // 长度降序
            return a < b; // 字典序升序
        });
        for (const string& w : words) {
            bool ok = true;
            // 检查 w 的所有真前缀是否都在集合中（除了 w 本身）
            for (int i = 1; i < (int)w.size(); i++) {
                if (word_set.find(w.substr(0, i)) == word_set.end()) { ok = false; break; }
            }
            if (ok) return w;
        }
        return "";
    }
};
