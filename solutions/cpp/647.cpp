// 647. Palindromic Substrings
#include "common.h"

class Solution {
public:
    // 中心扩展法：以单字符和两字符间隙为中心向两边扩散计数
    int countSubstrings(string s) {
        int n = (int)s.size(), res = 0;
        for (int k = 0; k < n; k++) {
            int i = k, j = k;                 // 单字符中心
            while (i >= 0 && j < n) {
                if (s[i] == s[j]) res++;
                else break;
                i--; j++;
            }
            i = k; j = k + 1;                 // 两字符间隙中心
            while (i >= 0 && j < n) {
                if (s[i] == s[j]) res++;
                else break;
                i--; j++;
            }
        }
        return res;
    }
};
