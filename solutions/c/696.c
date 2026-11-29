// 696. Count Binary Substrings
#include "common.h"

// 把字符串切成连续相同字符的段，答案为相邻两段长度的较小值之和
int countBinarySubstrings(char* s) {
    int ans = 0;
    int prev = 0, cur = 1;
    for (int i = 1; ; i++) {
        if (s[i] != '\0' && s[i] == s[i - 1]) {
            cur++;
        } else {
            ans += (prev < cur ? prev : cur);
            if (s[i] == '\0') break;
            prev = cur;
            cur = 1;
        }
    }
    return ans;
}
