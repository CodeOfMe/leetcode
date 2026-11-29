// 648. Replace Words
#include "common.h"

class Solution {
public:
    // 使用集合加速前缀查找，遍历每个单词寻找最短前缀替换
    string replaceWords(vector<string>& dictionary, string sentence) {
        unordered_set<string> s(dictionary.begin(), dictionary.end());
        // 按空格分割单词
        vector<string> words;
        string cur;
        for (char c : sentence) {
            if (c == ' ') { if (!cur.empty()) { words.push_back(cur); cur.clear(); } }
            else cur += c;
        }
        if (!cur.empty()) words.push_back(cur);

        string res;
        for (int j = 0; j < (int)words.size(); j++) {
            string& w = words[j];
            // 检查每个前缀是否在词典中
            for (int i = 1; i < (int)w.size(); i++) {
                if (s.count(w.substr(0, i))) { w = w.substr(0, i); break; }
            }
            if (j) res += " ";
            res += w;
        }
        return res;
    }
};
