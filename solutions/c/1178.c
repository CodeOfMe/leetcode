// 1178. Number of Valid Words for Each Puzzle
#include "common.h"

// 把每个单词的字母集合压成 bitmask 去重计数（对应 Python 里对 set(w) 的 Counter）。
// 对每个谜题 p：固定首字母 must，剩余字母集合 rest。答案 = 对所有 rest 的子集 sub 求
// cnt[sub | (1<<must)]，与 Python 里枚举 combinations(p[1:], l) 等价。
// 这里用排序数组 + 二分统计某个 mask 的出现次数，避免超大哈希表。
static int* g_masks; // 已排序的单词 mask 数组
static int g_n;

static int lower_bound(int x) {
    int lo = 0, hi = g_n;
    while (lo < hi) { int m = (lo + hi) / 2; if (g_masks[m] < x) lo = m + 1; else hi = m; }
    return lo;
}
static int upper_bound(int x) {
    int lo = 0, hi = g_n;
    while (lo < hi) { int m = (lo + hi) / 2; if (g_masks[m] <= x) lo = m + 1; else hi = m; }
    return lo;
}
static int cnt_of(int x) { return upper_bound(x) - lower_bound(x); }

static int cmpInt(const void* a, const void* b) { return (*(const int*)a - *(const int*)b); }

static int getmask(char* w) {
    int m = 0;
    for (char* p = w; *p; p++) m |= 1 << (*p - 'a');
    return m;
}

int* findNumOfValidWords(char** words, int wordsSize, char** puzzles, int puzzlesSize, int* returnSize) {
    g_masks = (int*)malloc(sizeof(int) * wordsSize);
    for (int i = 0; i < wordsSize; i++) g_masks[i] = getmask(words[i]);
    qsort(g_masks, wordsSize, sizeof(int), cmpInt);
    g_n = wordsSize;

    int* res = (int*)malloc(sizeof(int) * puzzlesSize);
    *returnSize = puzzlesSize;
    for (int i = 0; i < puzzlesSize; i++) {
        int must = 1 << (puzzles[i][0] - 'a');
        int mask = getmask(puzzles[i]) ^ must; // rest
        int total = 0;
        int sub = mask;
        while (1) {
            total += cnt_of(sub | must);
            if (sub == 0) break;
            sub = (sub - 1) & mask;
        }
        res[i] = total;
    }
    free(g_masks);
    return res;
}
