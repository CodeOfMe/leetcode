// 792. Number of Matching Subsequences
#include "common.h"

// 检查 word 是否是 s 的子序列：在 s 中从前往后依次查找每个字符
static bool check_subsequence(const char* s, const char* word) {
    int index = 0;
    for (const char* p = word; *p; p++) {
        const char* found = strstr(s + index, p);   // 从当前 index 起查找该字符
        if (!found) return false;
        index = (int)(found - s) + 1;
    }
    return true;
}

// 统计 words 中有多少字符串是 S 的子序列
int numMatchingSubseq(char* S, char** words, int wordsSize) {
    int total = 0;
    for (int i = 0; i < wordsSize; i++)
        if (check_subsequence(S, words[i])) total++;
    return total;
}
