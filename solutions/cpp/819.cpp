// 819. Most Common Word
#include "common.h"
class Solution {
public:
    // 用正则 \w+ 提取单词（字母/数字），转小写后统计非禁用词的最高频词
    string mostCommonWord(string paragraph, vector<string>& banned) {
        unordered_set<string> bannedSet(banned.begin(), banned.end());
        unordered_map<string, int> dic;
        int mx0 = 0;
        string mx1;
        int n = (int)paragraph.size();
        int i = 0;
        while (i < n) {
            auto isWord = [](char c) {
                return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
            };
            if (!isWord(paragraph[i])) { i++; continue; }
            string w;
            while (i < n && isWord(paragraph[i])) {
                char c = paragraph[i];
                if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
                w += c;
                i++;
            }
            if (bannedSet.count(w)) continue;
            dic[w] += 1;
            mx0 = max(mx0, dic[w]);
            if (mx0 == dic[w]) mx1 = w;
        }
        return mx1;
    }
};
