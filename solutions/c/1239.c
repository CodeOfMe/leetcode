// 1239. Maximum Length of a Concatenation of String with Unique Characters
#include "common.h"

// 忠实还原 Python 的 BFS 累加思路：bfs 里保存每个已拼出的字符串，
// 为便于 C 实现，用一个 26 位掩码表示字符集合、另存其长度。
typedef struct { unsigned mask; int len; } State1239;

// 过滤掉自身含重复字符的字符串（对应 Python 的 filter 条件）
static int toMask(const char* s, int* outLen) {
    unsigned mask = 0;
    int len = 0;
    for (int i = 0; s[i]; i++) {
        unsigned bit = 1u << (s[i] - 'a');
        if (mask & bit) return -1; // 有重复字符
        mask |= bit;
        len++;
    }
    *outLen = len;
    return (int)mask;
}

int maxLength(char** arr, int arrSize) {
    // 初始化队列，包含空字符串
    State1239* bfs = (State1239*)malloc(sizeof(State1239) * 4096);
    int sz = 1;
    bfs[0].mask = 0; bfs[0].len = 0;

    int capacity = 4096;
    for (int i = 0; i < arrSize; i++) {
        int blen;
        int mres = toMask(arr[i], &blen);
        if (mres < 0) continue;                 // 过滤掉含重复字符的字符串
        unsigned bmask = (unsigned)mres;

        // bfs += [a + b for a in bfs if not set(a) & set(b)]
        int cur = sz;
        for (int j = 0; j < cur; j++) {
            if (bfs[j].mask & bmask) continue;  // 字符集合无交集才能拼接
            if (sz == capacity) {
                capacity *= 2;
                bfs = (State1239*)realloc(bfs, sizeof(State1239) * capacity);
            }
            bfs[sz].mask = bfs[j].mask | bmask;
            bfs[sz].len = bfs[j].len + blen;
            sz++;
        }
    }

    int res = 0;                                // 返回最长字符串的长度
    for (int j = 0; j < sz; j++) if (bfs[j].len > res) res = bfs[j].len;
    free(bfs);
    return res;
}
