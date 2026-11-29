// 647. Palindromic Substrings
#include "common.h"

// 中心扩展法：分别以单字符和两字符间隙为中心向两边扩散计数
int countSubstrings(char* s) {
    int n = (int)strlen(s);
    int res = 0;
    for (int k = 0; k < n; k++) {
        // 以单个字符为中心
        int i = k, j = k;
        while (i >= 0 && j < n) {
            if (s[i] == s[j]) res++;
            else break;
            i--; j++;
        }
        // 以两个字符之间的空隙为中心
        i = k; j = k + 1;
        while (i >= 0 && j < n) {
            if (s[i] == s[j]) res++;
            else break;
            i--; j++;
        }
    }
    return res;
}
