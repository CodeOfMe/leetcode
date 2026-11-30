// 524. Longest Word in Dictionary through Deleting
#include "common.h"
class Solution {
public:
    // 在字典 d 中找出能由 s 删除若干字符得到的最长单词；长度相同则取字典序最小。
    string findLongestWord(string s, vector<string>& d) {
        // 按 (长度降序, 字典序升序) 排序
        sort(d.begin(), d.end(), [](const string& x, const string& y) {
            if (x.size() != y.size()) return x.size() > y.size();
            return x < y;
        });
        // 依次检查，第一个是 s 的子序列的即为答案
        for (const string& w : d) {
            size_t i = 0;
            for (char c : s) {
                if (i < w.size() && c == w[i]) i++;
            }
            if (i == w.size()) return w;
        }
        return "";
    }
};
