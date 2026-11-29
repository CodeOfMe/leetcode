// 541. Reverse String II
#include "common.h"
class Solution {
public:
    // 忠实移植 Python：每 2k 个字符一段，反转段内前 k 个字符（不足则全部反转）。
    string reverseStr(string s, int k) {
        int n = (int)s.size();
        string res;
        for (int i = 0; i < n; i += 2 * k) {
            string seg = s.substr(i, k);
            std::reverse(seg.begin(), seg.end());
            res += seg;
            res += s.substr(i + k, k);
        }
        return res;
    }
};
