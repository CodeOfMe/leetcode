// 833. Find And Replace in String
#include "common.h"
class Solution {
public:
    string findReplaceString(string s, vector<int>& indices, vector<string>& sources, vector<string>& targets) {
        // dic: 起始位置 -> (源串, 目标串)
        unordered_map<int, pair<string, string>> dic;
        for (int i = 0; i < (int)sources.size(); i++)
            if (s.find(sources[i], indices[i]) == (size_t)indices[i])
                dic[indices[i]] = {sources[i], targets[i]};
        string res; int j = 0;
        while (j < (int)s.size()) {
            auto it = dic.find(j);
            if (it != dic.end()) {
                res += it->second.second;            // 拼接目标串
                j += (int)it->second.first.size();   // 跳过源串
            } else {
                res += s[j++];
            }
        }
        return res;
    }
};
