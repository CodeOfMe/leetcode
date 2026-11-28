// 87. Scramble String
#include "common.h"

// 判断 s1、s2 是否为扰动（搅乱）字符串
static bool scramble(char* s1, char* s2, int n) {
    if (n == 0) return true;
    if (n == 1) return s1[0] == s2[0];

    // 字符频次相同（等价于排序后相等），否则不可能是扰动串
    int cnt[256] = {0};
    for (int i = 0; i < n; i++) {
        cnt[(unsigned char)s1[i]]++;
        cnt[(unsigned char)s2[i]]--;
    }
    for (int c = 0; c < 256; c++)
        if (cnt[c] != 0) return false;

    // 长度小于 4 或两串相同直接判真
    if (n < 4 || strncmp(s1, s2, n) == 0) return true;

    for (int i = 1; i < n; i++) {
        if ((scramble(s1, s2, i) && scramble(s1 + i, s2 + i, n - i)) ||
            (scramble(s1, s2 + n - i, i) && scramble(s1 + i, s2, n - i)))
            return true;
    }
    return false;
}

bool isScramble(char* s1, char* s2) {
    int n = (int)strlen(s1), m = (int)strlen(s2);
    if (n != m) return false;
    return scramble(s1, s2, n);
}
