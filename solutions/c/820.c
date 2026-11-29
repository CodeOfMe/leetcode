// 820. Short Encoding of Words
#include "common.h"

// 用集合去重，再删除每个单词的所有非空真后缀，最后求剩余单词长度+1 之和。
static int cmp_str(const void* a, const void* b) {
    return strcmp(*(const char* const*)a, *(const char* const*)b);
}

int minimumLengthEncoding(char** words, int wordsSize) {
    // 集合用排序数组 + 二分查找模拟
    char** set = (char**)malloc(sizeof(char*) * wordsSize);
    int n = 0;
    for (int i = 0; i < wordsSize; i++) {
        if (bsearch(&words[i], set, n, sizeof(char*), cmp_str) == NULL)
            set[n++] = words[i];
    }
    qsort(set, n, sizeof(char*), cmp_str);

    // 删除每个单词的非空真后缀
    for (int i = 0; i < wordsSize; i++) {
        int len = (int)strlen(words[i]);
        for (int s = 1; s < len; s++) {
            char* suf = words[i] + s;
            char** it = bsearch(&suf, set, n, sizeof(char*), cmp_str);
            if (it != NULL) {
                int idx = (int)(it - set);
                // 删除：把后面元素前移
                for (int k = idx; k < n - 1; k++) set[k] = set[k + 1];
                n--;
            }
        }
    }

    int res = 0;
    for (int i = 0; i < n; i++) res += (int)strlen(set[i]) + 1;
    free(set);
    return res;
}
