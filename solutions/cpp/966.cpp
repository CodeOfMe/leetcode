// 966. 元音拼写检查器 (Vowel Spellchecker)
#include "common.h"

class Solution {
    // 转小写
    string lower(string s) {
        for (char &c : s) if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
        return s;
    }
    // 转小写并把元音替换为 '*'
    string vowel(string s) {
        s = lower(s);
        for (char &c : s)
            if (c=='a'||c=='e'||c=='i'||c=='o'||c=='u') c = '*';
        return s;
    }
public:
    vector<string> spellchecker(vector<string>& wordlist, vector<string>& queries) {
        // 原始单词集合
        unordered_set<string> st(wordlist.begin(), wordlist.end());
        // cap: 小写 -> 原词；vow: 去元音 -> 原词（保留首个）
        unordered_map<string, string> cap, vow;
        for (auto &w : wordlist) {
            string nc = lower(w), nv = vowel(w);
            if (!cap.count(nc)) cap[nc] = w;
            if (!vow.count(nv)) vow[nv] = w;
        }
        vector<string> ans;
        for (auto &w : queries) {
            if (st.count(w)) {
                ans.push_back(w);          // 精确匹配
            } else if (cap.count(lower(w))) {
                ans.push_back(cap[lower(w)]); // 大小写匹配
            } else if (vow.count(vowel(w))) {
                ans.push_back(vow[vowel(w)]); // 元音匹配
            } else {
                ans.push_back("");         // 未找到
            }
        }
        return ans;
    }
};
