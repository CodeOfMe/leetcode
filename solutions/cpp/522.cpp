// 522. Longest Uncommon Subsequence II
#include "common.h"
class Solution {
    // 判断 s 是否为 t 的子序列
    bool find(const string& s, const string& t) {
        int i = 0, ls = (int)s.size();
        if (ls == 0) return true;
        for (char c : t) {
            if (c == s[i]) {
                i++;
                if (i == ls) return true;
            }
        }
        return false;
    }
public:
    // 按长度降序排序，优先检查较长的字符串；若某串只被自身包含，即为非公共子序列。
    int findLUSlength(vector<string>& strs) {
        vector<string> arr = strs;
        sort(arr.begin(), arr.end(), [](const string& a, const string& b) {
            if (a.size() != b.size()) return a.size() > b.size();   // 长度降序
            return a < b;                                           // 字典序升序
        });
        for (const string& s : arr) {
            int cnt = 0;
            for (const string& t : strs)
                if (find(s, t)) cnt++;
            if (cnt == 1) return (int)s.size();   // 只有自身包含它
        }
        return -1;
    }
};
