// 290. Word Pattern
#include "common.h"
class Solution {
public:
    bool wordPattern(string pattern, string s) {
        // 按空格切分出单词
        vector<string> words;
        string cur;
        for (char c : s) {
            if (c == ' ') { if (!cur.empty()) words.push_back(cur); cur.clear(); }
            else cur.push_back(c);
        }
        if (!cur.empty()) words.push_back(cur);

        // 单词数与模式长度必须相等
        if ((int)words.size() != (int)pattern.size()) return false;

        // 维护 word -> pattern 字符 的双射映射
        unordered_map<string, char> dic;
        for (int i = 0; i < (int)words.size(); i++) {
            char p0 = pattern[i];
            bool valUsed = false;
            for (auto& kv : dic) if (kv.second == p0) { valUsed = true; break; }
            if (!valUsed && dic.find(words[i]) == dic.end()) {
                dic[words[i]] = p0;
            } else {
                auto it = dic.find(words[i]);
                if (it == dic.end() || it->second != p0) return false;
            }
        }
        return true;
    }
};
