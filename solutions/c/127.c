// 127. Word Ladder
#include "common.h"

// 逐层 BFS 求最短转换序列长度：每层尝试所有单字母替换，
// 命中 endWord 时返回当前路径长度；整层访问后从词表移除已见单词。
int ladderLength(char* beginWord, char* endWord, char** wordList, int wordListSize) {
    int n = (int)strlen(beginWord);

    int* avail = (int*)malloc(sizeof(int) * (wordListSize > 0 ? wordListSize : 1));
    int endIn = 0;
    for (int k = 0; k < wordListSize; k++) {
        avail[k] = 1;
        if (strcmp(wordList[k], endWord) == 0) endIn = 1;
    }
    if (!endIn) { free(avail); return 0; }

    // 当前层单词
    int lcnt = 1, lcap = 16;
    char** layer = (char**)malloc(sizeof(char*) * lcap);
    layer[0] = strdup(beginWord);
    int len = 1;

    while (lcnt > 0) {
        len++;
        int ncnt = 0, ncap = 16;
        char** newlayer = (char**)malloc(sizeof(char*) * ncap);
        int* added = (int*)calloc(wordListSize > 0 ? wordListSize : 1, sizeof(int));

        for (int a = 0; a < lcnt; a++) {
            char* w = layer[a];
            for (int i = 0; i < n; i++) {
                char saved = w[i];
                for (char c = 'a'; c <= 'z'; c++) {
                    if (c == saved) continue;
                    w[i] = c;
                    if (strcmp(w, endWord) == 0) {
                        // 命中目标，路径长度为当前层长度
                        return len;
                    }
                    for (int k = 0; k < wordListSize; k++) {
                        if (avail[k] && strcmp(wordList[k], w) == 0) {
                            added[k] = 1;
                            if (ncnt == ncap) { ncap *= 2; newlayer = (char**)realloc(newlayer, sizeof(char*) * ncap); }
                            newlayer[ncnt++] = strdup(w);
                        }
                    }
                }
                w[i] = saved;
            }
        }
        for (int k = 0; k < wordListSize; k++) if (added[k]) avail[k] = 0;
        free(added);
        for (int a = 0; a < lcnt; a++) free(layer[a]);
        free(layer);
        layer = newlayer;
        lcnt = ncnt;
    }
    free(avail);
    return 0;
}
