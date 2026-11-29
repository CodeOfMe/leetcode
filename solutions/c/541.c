// 541. Reverse String II
#include "common.h"

// 忠实移植 Python：每 2k 个字符为一段，反转段内前 k 个字符（不足则全部反转）。
char* reverseStr(char* s, int k) {
    int n = (int)strlen(s);
    for (int i = 0; i < n; i += 2 * k) {
        int l = i;
        int r = (i + k <= n) ? (i + k - 1) : (n - 1);   // 反转 [i, min(i+k-1, n-1)]
        while (l < r) {
            char t = s[l]; s[l] = s[r]; s[r] = t;
            l++; r--;
        }
    }
    return s;
}
