// 692. Top K Frequent Words
#include "common.h"

// 统计词频后按 (-频率, 字典序) 排序，取前 k 个，对应 Python 的 sorted(...key=lambda x: (-x[1],x[0]))
typedef struct { char* word; int freq; } WFreq;

static int cmp(const void* a, const void* b) {
    const WFreq* x = (const WFreq*)a;
    const WFreq* y = (const WFreq*)b;
    if (x->freq != y->freq) return y->freq - x->freq;   // 频率降序
    return strcmp(x->word, y->word);                    // 字典序升序
}

char** topKFrequent(char** words, int wordsSize, int k, int* returnSize) {
    WFreq* arr = (WFreq*)malloc(sizeof(WFreq) * wordsSize);
    int m = 0;
    for (int i = 0; i < wordsSize; i++) {
        int found = -1;
        for (int j = 0; j < m; j++) {
            if (strcmp(arr[j].word, words[i]) == 0) { found = j; break; }
        }
        if (found >= 0) arr[found].freq++;
        else { arr[m].word = words[i]; arr[m].freq = 1; m++; }
    }
    qsort(arr, m, sizeof(WFreq), cmp);
    char** res = (char**)malloc(sizeof(char*) * k);
    for (int i = 0; i < k; i++) res[i] = arr[i].word;
    *returnSize = k;
    free(arr);
    return res;
}
