// 306. Additive Number
#include "common.h"

// 枚举前两个数 (s1=num[:i], s2=num[i:j])，其余交给 DFS 校验加法序列。
// 与 Python 一致跳过前导零(长度>1 且以 '0' 开头)的情况。用 long long 存数值。
static long long sub2ll(const char* s, int start, int len) {
    long long v = 0;
    for (int k = 0; k < len; k++) v = v * 10 + (s[start + k] - '0');
    return v;
}

static int numdigits(long long x) {
    int d = 1;
    while (x >= 10) { x /= 10; d++; }
    return d;
}

static bool dfs(const char* num, int len, long long pre1, long long pre2, int i) {
    if (i == len) return true;          // 恰好遍历完
    long long sm = pre1 + pre2;
    int l = numdigits(sm);
    int avail = len - i;
    if (avail < l) return false;         // 剩余位数不足，不可能相等
    long long nw = sub2ll(num, i, l);
    return nw == sm && dfs(num, len, pre2, nw, i + l);
}

bool isAdditiveNumber(char* num) {
    int len = (int)strlen(num);
    for (int i = 1; i <= len - 2; i++) {
        if (num[0] == '0' && i > 1) break;            // s1 前导零，后续更长必也非法
        long long p1 = sub2ll(num, 0, i);
        for (int j = i + 1; j <= len - 1; j++) {
            if (num[i] == '0' && (j - i) > 1) break;  // s2 前导零
            long long p2 = sub2ll(num, i, j - i);
            if (dfs(num, len, p1, p2, j)) return true;
        }
    }
    return false;
}
