// 1170. Compare Strings by Frequency of the Smallest Character
#include "common.h"

// f(s) = 最小字符的出现次数。把 words 的 f 值排序，对每个 query 二分统计比它大的个数。
static int freq(const char* s) {
    char minc = 'z' + 1;
    int c = 0;
    for (const char* p = s; *p; p++) {
        if (*p < minc) { minc = *p; c = 1; }
        else if (*p == minc) c++;
    }
    return c;
}

static int cmpInt(const void* a, const void* b) {
    return (*(const int*)a - *(const int*)b);
}

int* numSmallerByFrequency(char** queries, int queriesSize, char** words, int wordsSize, int* returnSize) {
    int* f = (int*)malloc(sizeof(int) * wordsSize);
    for (int i = 0; i < wordsSize; i++) f[i] = freq(words[i]);
    qsort(f, wordsSize, sizeof(int), cmpInt); // 对应 sorted(...)

    int* res = (int*)malloc(sizeof(int) * queriesSize);
    *returnSize = queriesSize;
    for (int i = 0; i < queriesSize; i++) {
        int v = freq(queries[i]);
        // 对应 bisect(f, v)（即 bisect_right）：第一个 > v 的位置
        int lo = 0, hi = wordsSize;
        while (lo < hi) { int m = (lo + hi) / 2; if (f[m] <= v) lo = m + 1; else hi = m; }
        res[i] = wordsSize - lo;
    }
    free(f);
    return res;
}
