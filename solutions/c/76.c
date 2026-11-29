// 76. Minimum Window Substring
#include "common.h"

// 忠实还原 Python 思路：先扩张右端直到覆盖 t 的全部不同字符，
// 再滑动窗口收缩左端，记录最小覆盖子串。
// 用哈希表统计字符频次（字符范围有限，这里用 128 的数组等价于 Python 的 dict）。
static int idx_of(char c) { return (unsigned char)c; }

char* minWindow(char* s, char* t) {
    int cnt_s[128], cnt_t[128];
    for (int i = 0; i < 128; i++) { cnt_s[i] = 0; cnt_t[i] = 0; }
    int n = (int)strlen(s);
    int distinct = 0;
    for (int i = 0; t[i]; i++) {
        int c = idx_of(t[i]);
        if (cnt_t[c] == 0) distinct++;
        cnt_t[c]++;
    }
    int left = 0, r = -1;
    int L = 0, l = 0;
    // 扩张右端直到覆盖 t 的全部不同字符
    while (left < distinct) {
        r++;
        if (r >= n) { s[0] = '\0'; return s; }   // 超出 s 长度，返回空串
        int c = idx_of(s[r]);
        cnt_s[c]++;
        if (cnt_t[c] > 0 && cnt_s[c] == cnt_t[c]) left++;
    }
    int R = r;
    cnt_s[idx_of(s[r])]--;
    // 滑动窗口寻找最小覆盖子串的右边界
    while (l < r && r < n) {
        cnt_s[idx_of(s[r])]++;
        while (cnt_t[idx_of(s[l])] == 0 || cnt_s[idx_of(s[l])] > cnt_t[idx_of(s[l])]) {
            cnt_s[idx_of(s[l])]--;
            l++;
        }
        if (r - l < R - L) { L = l; R = r; }
        r++;
    }
    int len = R - L + 1;
    char* res = (char*)malloc(sizeof(char) * (len + 1));
    memcpy(res, s + L, len);
    res[len] = '\0';
    return res;
}
