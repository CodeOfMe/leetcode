// 696. Count Binary Substrings
#include "common.h"
class Solution {
public:
    // 把字符串切成连续相同字符的段，累加相邻段长度的较小值
    int countBinarySubstrings(string s) {
        int ans = 0, prev = 0, cur = 1;
        for (int i = 1; ; i++) {
            if (i < (int)s.size() && s[i] == s[i - 1]) {
                cur++;
            } else {
                ans += min(prev, cur);
                if (i == (int)s.size()) break;
                prev = cur;
                cur = 1;
            }
        }
        return ans;
    }
};
