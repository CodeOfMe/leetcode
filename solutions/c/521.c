// 521. Longest Uncommon Subsequence I
#include "common.h"

// 若两串相等则不存在非公共子序列，返回 -1；否则返回两串长度的较大者。
int findLUSlength(char* a, char* b) {
    if (strcmp(a, b) == 0) return -1;
    int la = (int)strlen(a), lb = (int)strlen(b);
    return la > lb ? la : lb;
}
