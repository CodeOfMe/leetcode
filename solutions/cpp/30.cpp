// 30. Substring with Concatenation of All Words
#include "common.h"
class Solution {
public:
    // 对每个起点，按单词长度切片，逐个匹配词频表，全部匹配则记录起点
    vector<int> findSubstring(string s, vector<string>& words) {
        vector<int> res;
        if (s.empty() || words.empty()) return res;

        // 统计每个单词出现次数
        unordered_map<string, int> cnt;
        for (auto& w : words) cnt[w]++;

        int l_word = (int)words[0].size();
        int l_words = l_word * (int)words.size();
        int cnt_words = (int)words.size();

        for (int i = 0; i + l_words <= (int)s.size(); i++) {
            unordered_map<string, int> cur = cnt;
            int j = i;
            for (int t = 0; t < cnt_words; t++) {
                string w = s.substr(j, l_word);
                auto it = cur.find(w);
                if (it != cur.end()) {
                    // 计数为 1 时移除该键，否则减一
                    if (it->second == 1) cur.erase(it);
                    else it->second--;
                } else {
                    break;
                }
                j += l_word;
            }
            if (cur.empty()) res.push_back(i);
        }
        return res;
    }
};
