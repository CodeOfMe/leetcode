// 1078. Occurrences After Bigram
#include "common.h"

// 查找给定文本中，紧随在特定单词对 (first, second) 之后的第三个单词
char** findOcurrences(char* text, char* first, char* second, int* returnSize) {
    // 将输入文本按空格分割成单词数组
    int n = 0, cap = 16;
    char** words = (char**)malloc(sizeof(char*) * cap);
    char* tok = strtok(text, " ");
    while (tok) {
        if (n == cap) { cap *= 2; words = (char**)realloc(words, sizeof(char*) * cap); }
        words[n++] = tok;
        tok = strtok(NULL, " ");
    }

    // 找到满足 text[i-2]==first 且 text[i-1]==second 的第三词
    int rcap = 16, rcnt = 0;
    char** res = (char**)malloc(sizeof(char*) * rcap);
    for (int i = 2; i < n; i++) {
        if (strcmp(words[i - 1], second) == 0 && strcmp(words[i - 2], first) == 0) {
            if (rcnt == rcap) { rcap *= 2; res = (char**)realloc(res, sizeof(char*) * rcap); }
            res[rcnt++] = strdup(words[i]);
        }
    }
    free(words);
    *returnSize = rcnt;
    return res;
}
