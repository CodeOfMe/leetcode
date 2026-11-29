// 44. Wildcard Matching
#include "common.h"
class Solution {
public:
    bool isMatch(string s, string p) {
        // 贪心双指针 + 星号回溯。'?' 匹配单个字符，'*' 匹配任意长度子串。
        int sp = 0, pp = 0, match = 0;
        int star = -1; // 记录最近一个 '*' 的位置
        while (sp < (int)s.size()) {
            if (pp < (int)p.size() && (s[sp] == p[pp] || p[pp] == '?')) {
                sp++; pp++;
            } else if (pp < (int)p.size() && p[pp] == '*') {
                star = pp; match = sp; pp++;
            } else if (star != -1) {
                pp = star + 1; match++; sp = match;
            } else {
                return false;
            }
        }
        while (pp < (int)p.size() && p[pp] == '*') pp++;
        return pp == (int)p.size();
    }
};
