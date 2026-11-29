// 720. Longest Word in Dictionary
#include "common.h"

// 给定字符串列表，找出由列表中的有效前缀组成的最长字符串。
// 按 (-长度, 字典序) 排序后，检查每个词的所有真前缀是否都在集合中。
static int cmp_str_len(const void* pa, const void* pb) {
    const char* a = *(const char* const*)pa;
    const char* b = *(const char* const*)pb;
    size_t la = strlen(a), lb = strlen(b);
    if (la != lb) return (la < lb) - (la > lb); // 长度降序
    return strcmp(a, b); // 字典序升序
}

char* longestWord(char** words, int wordsSize) {
    // 排序：长度降序，长度相同按字典序升序
    qsort(words, wordsSize, sizeof(char*), cmp_str_len);

    // 用集合存储 words 以提高查找速度（这里用线性查找模拟集合）
    for (int idx = 0; idx < wordsSize; idx++) {
        char* w = words[idx];
        int len = (int)strlen(w);
        bool ok = true;
        // 检查 w 的所有真前缀是否都在 words 中（除了 w 本身）
        for (int i = 1; i < len && ok; i++) {
            char pref[1024];
            memcpy(pref, w, i);
            pref[i] = '\0';
            bool found = false;
            for (int j = 0; j < wordsSize; j++) {
                if (j != idx && strcmp(words[j], pref) == 0) { found = true; break; }
            }
            if (!found) ok = false;
        }
        if (ok) return w;
    }
    return "";
}
