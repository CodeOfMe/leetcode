// 451. Sort Characters By Frequency
#include "common.h"

// 统计每个字符频率，按频率降序重排（忠实还原 Counter + 降序排序）
static int freq[256];
static char chars[256];

static int cmp_desc(const void* a, const void* b) {
    unsigned char ca = *(const unsigned char*)a;
    unsigned char cb = *(const unsigned char*)b;
    if (freq[cb] != freq[ca]) return freq[cb] - freq[ca];
    return (int)ca - (int)cb;
}

char* frequencySort(char* s) {
    for (int i = 0; i < 256; i++) freq[i] = 0;
    int n = (int)strlen(s);
    for (int i = 0; i < n; i++) freq[(unsigned char)s[i]]++;
    int m = 0;
    for (int i = 0; i < 256; i++) if (freq[i] > 0) chars[m++] = (char)i;
    qsort(chars, m, sizeof(char), cmp_desc);
    char* res = (char*)malloc((size_t)n + 1);
    int idx = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < freq[(unsigned char)chars[i]]; j++)
            res[idx++] = chars[i];
    res[idx] = '\0';
    return res;
}
