// 139. Word Break
#include "common.h"

// 单词集合：排序数组 + 二分查找，模拟 Python 的 set 成员判断
static bool inWords(char** words, int wn, const char* sub) {
    int l = 0, r = wn - 1;
    while (l <= r) {
        int m = (l + r) / 2;
        int c = strcmp(words[m], sub);
        if (c == 0) return true;
        if (c < 0) l = m + 1; else r = m - 1;
    }
    return false;
}

// 忠实移植 Python：rightmosts 记录可达的右边界，逐结束位置检查
bool wordBreak(char* s, char** wordDict, int wordDictSize) {
    // 排序 wordDict 以便二分
    for (int i = 0; i < wordDictSize; i++)
        for (int j = i + 1; j < wordDictSize; j++)
            if (strcmp(wordDict[i], wordDict[j]) > 0) {
                char* t = wordDict[i]; wordDict[i] = wordDict[j]; wordDict[j] = t;
            }

    int n = (int)strlen(s);
    int* rightmosts = (int*)malloc(sizeof(int) * (n + 2));
    int rc = 1; rightmosts[0] = 0;

    for (int i = 1; i <= n; i++) {
        for (int k = 0; k < rc; k++) {
            int last = rightmosts[k];
            // 取子串 s[last:i]
            int len = i - last;
            char* sub = (char*)malloc(len + 1);
            memcpy(sub, s + last, len); sub[len] = 0;
            bool hit = inWords(wordDict, wordDictSize, sub);
            free(sub);
            if (hit) {
                rightmosts[rc++] = i;
                if (i == n) { free(rightmosts); return true; }
                break;
            }
        }
    }
    free(rightmosts);
    return false;
}
