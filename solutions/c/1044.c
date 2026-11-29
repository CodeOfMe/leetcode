// 1044. Longest Duplicate Substring
#include "common.h"

// 二分长度 + 滚动哈希（Rabin-Karp），思路与 Python 一致。
// Python 用 mod 2^63-1，这里用 64 位无符号自然溢出（mod 2^64）等价。
// seen 用开放寻址哈希集合保存 u64 哈希值（用 used 数组标记占用，0 值也能存）。

typedef struct {
    unsigned long long* keys;
    unsigned char* used;
    int cap, mask;
} HashSet;

static void hs_init(HashSet* h, int cap) {
    h->cap = cap; h->mask = cap - 1;
    h->keys = (unsigned long long*)calloc(cap, sizeof(unsigned long long));
    h->used = (unsigned char*)calloc(cap, 1);
}
static void hs_free(HashSet* h) { free(h->keys); free(h->used); }
static int hs_add(HashSet* h, unsigned long long k) { // 已存在返回 1，否则插入返回 0
    unsigned long long x = k;
    x ^= x >> 33; x *= 0xff51afd7ed558ccdULL; x ^= x >> 33;
    int idx = (int)(x & (unsigned long long)h->mask);
    while (h->used[idx]) {
        if (h->keys[idx] == k) return 1;
        idx = (idx + 1) & h->mask;
    }
    h->used[idx] = 1; h->keys[idx] = k;
    return 0;
}

// 是否存在长度为 L 的重复子串，命中写入 out
static int testU64(const char* S, int n, int L, int* out) {
    unsigned long long p = 1;
    for (int i = 0; i < L; i++) p = p * 26;
    unsigned long long cur = 0;
    for (int i = 0; i < L; i++) cur = cur * 26 + (unsigned long long)(S[i] - 'a');
    HashSet seen;
    hs_init(&seen, 1 << 18); // 容量足够容纳窗口数
    hs_add(&seen, cur);
    int found = 0;
    for (int i = L; i < n; i++) {
        cur = cur * 26 + (unsigned long long)(S[i] - 'a')
              - (unsigned long long)(S[i - L] - 'a') * p;
        if (hs_add(&seen, cur)) { *out = i - L + 1; found = 1; break; }
    }
    hs_free(&seen);
    return found;
}

char* longestDupSubstring(char* s) {
    int n = (int)strlen(s);
    int res = 0, lo = 0, hi = n;
    while (lo < hi) {
        int mi = (lo + hi + 1) / 2;
        int pos = 0;
        if (testU64(s, n, mi, &pos)) { lo = mi; res = pos; }
        else hi = mi - 1;
    }
    char* ans = (char*)malloc(sizeof(char) * (lo + 1));
    memcpy(ans, s + res, lo);
    ans[lo] = '\0';
    return ans;
}
