// 524. Longest Word in Dictionary through Deleting
#include "common.h"

// 在字典 d 中找出能由 s 删除若干字符得到的最长单词；
// 长度相同则取字典序最小。
bool isSubsequence(const char* w, const char* s) {
    size_t wl = strlen(w);
    if (wl == 0) return true;
    size_t i = 0;
    for (; *s; s++) {
        if (*s == w[i]) {
            i++;
            if (i == wl) return true;
        }
    }
    return false;
}

// 排序比较：长度降序，长度相同则字典序升序
static int cmp_words(const void* a, const void* b) {
    const char* x = *(const char* const*)a;
    const char* y = *(const char* const*)b;
    size_t lx = strlen(x), ly = strlen(y);
    if (lx != ly) return (lx < ly) ? 1 : -1;   // 长度降序
    return strcmp(x, y);                        // 字典序升序
}

char* findLongestWord(char* s, char** d, int dSize) {
    // 对字典按 (长度降序, 字典序升序) 排序
    char** words = (char**)malloc(sizeof(char*) * dSize);
    for (int i = 0; i < dSize; i++) words[i] = d[i];
    qsort(words, dSize, sizeof(char*), cmp_words);

    // 依次检查，第一个是 s 的子序列的即为答案
    for (int i = 0; i < dSize; i++) {
        if (isSubsequence(words[i], s)) {
            return words[i];
        }
    }
    // 没有匹配，返回空字符串
    free(words);
    return strdup("");
}
