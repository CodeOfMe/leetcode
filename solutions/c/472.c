// 472. Concatenated Words
#include "common.h"

// 递归检查 w 能否由集合中的其它单词拼接而成（忠实还原 Python 的 check）
static char** g_words;
static int g_n;
static bool* g_in; // 模拟 Python 里 set 的 remove/add

static bool in_set(const char* sub, int sublen) {
    for (int j = 0; j < g_n; j++) {
        if (g_in[j] && (int)strlen(g_words[j]) == sublen && strncmp(g_words[j], sub, sublen) == 0)
            return true;
    }
    return false;
}

static bool check(const char* w, int wlen) {
    if (in_set(w, wlen)) return true;
    for (int i = 1; i < wlen; i++) {
        if (in_set(w, i) && check(w + i, wlen - i)) return true;
    }
    return false;
}

char** findAllConcatenatedWordsInADict(char** words, int wordsSize, int* returnSize) {
    g_words = words; g_n = wordsSize;
    g_in = (bool*)malloc(sizeof(bool) * (wordsSize > 0 ? wordsSize : 1));
    for (int i = 0; i < wordsSize; i++) g_in[i] = true;
    char** res = (char**)malloc(sizeof(char*) * (wordsSize > 0 ? wordsSize : 1));
    int rc = 0;
    for (int i = 0; i < wordsSize; i++) {
        g_in[i] = false; // 移除当前单词
        if (check(words[i], (int)strlen(words[i]))) res[rc++] = words[i];
        g_in[i] = true;  // 加回集合
    }
    free(g_in);
    *returnSize = rc;
    return res;
}
