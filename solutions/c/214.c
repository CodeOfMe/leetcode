// 214. Shortest Palindrome
#include "common.h"

// 反向 s[k..n-1] 写入 out 并返回长度，模拟 Python 的 s[k:][::-1]（k 越界则为空串）
static int rev_suffix(const char* s, int n, int k, char* out) {
    if (k >= n) { out[0] = '\0'; return 0; }
    int len = n - k;
    for (int t = 0; t < len; t++) out[t] = s[n - 1 - t];
    out[len] = '\0';
    return len;
}

char* shortestPalindrome(char* s) {
    int n = (int)strlen(s);
    char* pre = (char*)malloc(sizeof(char) * (n + 1));
    int preLen = 0; pre[0] = '\0';
    // Python: for i in range(1, len(s)//2 + 2)，即 i 从 1 到 n//2+1
    int maxI = n / 2 + 1;
    for (int i = 1; i <= maxI; i++) {
        int plen = i < n ? i : n; // len(s[:i]) = min(i, n)，即 s[:i][::-1] 的长度
        int matched = 0;
        // 分支1: s[i-1:].startswith(s[:i][::-1])，比较位置 pos=i-1
        int pos = i - 1;
        if (pos >= 0 && n - pos >= plen) {
            matched = 1;
            for (int j = 0; j < plen; j++) {
                if (s[pos + j] != s[plen - 1 - j]) { matched = 0; break; }
            }
        }
        if (matched) {
            preLen = rev_suffix(s, n, 2 * i - 1, pre);
        } else {
            // 分支2: s[i:].startswith(s[:i][::-1])，比较位置 pos=i
            matched = 0;
            pos = i;
            if (n - pos >= plen) {
                matched = 1;
                for (int j = 0; j < plen; j++) {
                    if (s[pos + j] != s[plen - 1 - j]) { matched = 0; break; }
                }
            }
            if (matched) {
                preLen = rev_suffix(s, n, 2 * i, pre);
            }
        }
    }
    // 返回 pre + s
    char* res = (char*)malloc(sizeof(char) * (preLen + n + 1));
    memcpy(res, pre, preLen);
    memcpy(res + preLen, s, n);
    res[preLen + n] = '\0';
    free(pre);
    return res;
}
