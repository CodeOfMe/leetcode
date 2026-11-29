// 521. Longest Uncommon Subsequence I
#include "common.h"
class Solution {
public:
    // 若两串相等则不存在非公共子序列，返回 -1；否则返回两串长度的较大者。
    int findLUSlength(string a, string b) {
        if (a == b) return -1;
        return max((int)a.size(), (int)b.size());
    }
};
