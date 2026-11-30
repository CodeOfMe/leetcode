// 820. Short Encoding of Words
#include "common.h"
class Solution {
public:
    // 用集合去重，再删除每个单词的所有非空真后缀，最后求剩余单词长度+1 之和。
    int minimumLengthEncoding(vector<string>& words) {
        unordered_set<string> s(words.begin(), words.end());
        for (const string& word : words) {
            for (int i = 1; i < (int)word.size(); i++) {
                s.erase(word.substr(i));
            }
        }
        int res = 0;
        for (const string& w : s) res += (int)w.size() + 1;
        return res;
    }
};
