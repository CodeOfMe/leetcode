// 5. Longest Palindromic Substring
#include "common.h"

// 检查并扩展回文子串的辅助函数：从 [l,r] 向两边扩张，返回回文子串的左右边界
static void check(char* s, int n, int l, int r, int* outL, int* outR) {
    while (l >= 0 && r < n && s[l] == s[r]) {
        l -= 1;
        r += 1;
    }
    *outL = l + 1;
    *outR = r;  // 半开区间 [l+1, r)
}

char* longestPalindrome(char* s) {
    int n = (int)strlen(s);
    int bl = 0, br = 0, best = -1;  // 最优回文的区间 [bl, br)

    // 构建所有可能的奇数长度回文子串，取最长
    for (int i = 0; i < n; i++) {
        int l, r;
        check(s, n, i, i, &l, &r);
        if (r - l > best) { best = r - l; bl = l; br = r; }
    }
    // 构建所有可能的偶数长度回文子串（仅当相邻两字符相等）
    for (int i = 0; i + 1 < n; i++) {
        if (s[i] == s[i + 1]) {
            int l, r;
            check(s, n, i, i + 1, &l, &r);
            if (r - l > best) { best = r - l; bl = l; br = r; }
        }
    }

    if (best < 0) {  // 空串返回空字符串
        char* res = (char*)malloc(1);
        res[0] = '\0';
        return res;
    }
    char* res = (char*)malloc(best + 1);
    memcpy(res, s + bl, best);
    res[best] = '\0';
    return res;
}
