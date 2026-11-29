// 126. Word Ladder II
#include "common.h"

// 返回 LeetCode 的扁平结构：res 是所有路径按顺序拼接的字符串数组，
// *returnColumnSizes 给出每条路径的单词个数，*returnSize 给出路径条数。
// 算法忠实还原 Python：逐层 BFS 扩展路径，整层访问后从词表移除。
char** findLadders(char* beginWord, char* endWord, char** wordList, int wordListSize,
                   int* returnSize, int** returnColumnSizes) {
    int n = (int)strlen(beginWord);

    // 词表是否可用（整层访问后剔除）
    int* avail = (int*)malloc(sizeof(int) * (wordListSize > 0 ? wordListSize : 1));
    int endIdx = -1;
    for (int k = 0; k < wordListSize; k++) {
        avail[k] = 1;
        if (strcmp(wordList[k], endWord) == 0) endIdx = k;
    }
    if (endIdx == -1) {
        *returnSize = 0;
        *returnColumnSizes = NULL;
        free(avail);
        return NULL;
    }

    // 每条路径存为 char** 数组 + 长度
    int lcnt = 0, lcap = 16;
    char*** paths = (char***)malloc(sizeof(char**) * lcap);
    int* plen = (int*)malloc(sizeof(int) * lcap);
    char** p0 = (char**)malloc(sizeof(char*));
    p0[0] = strdup(beginWord);
    paths[lcnt] = p0; plen[lcnt] = 1; lcnt++;

    // 结果收集
    int rcnt = 0, rcap = 16, flat = 0, fcap = 16;
    int* rcol = (int*)malloc(sizeof(int) * rcap);
    char** res = (char**)malloc(sizeof(char*) * fcap);
    int found = 0;

    while (lcnt > 0 && !found) {
        int ncnt = 0, ncap = 16;
        char*** newpaths = (char***)malloc(sizeof(char**) * ncap);
        int* nplen = (int*)malloc(sizeof(int) * ncap);
        int* added = (int*)calloc(wordListSize > 0 ? wordListSize : 1, sizeof(int));

        for (int a = 0; a < lcnt; a++) {
            char* w = paths[a][plen[a] - 1];
            if (strcmp(w, endWord) == 0) {
                // 命中目标，记录整条路径
                if (rcnt == rcap) {
                    rcap *= 2; rcol = (int*)realloc(rcol, sizeof(int) * rcap);
                }
                for (int t = 0; t < plen[a]; t++) {
                    if (flat == fcap) { fcap *= 2; res = (char**)realloc(res, sizeof(char*) * fcap); }
                    res[flat++] = paths[a][t];
                }
                rcol[rcnt++] = plen[a];
                // paths[a] 的字符串所有权转移给 res
                free(paths[a]);
                plen[a] = 0;
                found = 1;
                continue;
            }
            for (int i = 0; i < n; i++) {
                char saved = w[i];
                for (char c = 'a'; c <= 'z'; c++) {
                    if (c == saved) continue;
                    w[i] = c;
                    for (int k = 0; k < wordListSize; k++) {
                        if (avail[k] && strcmp(wordList[k], w) == 0) {
                            added[k] = 1;
                            if (ncnt == ncap) {
                                ncap *= 2;
                                newpaths = (char***)realloc(newpaths, sizeof(char**) * ncap);
                                nplen = (int*)realloc(nplen, sizeof(int) * ncap);
                            }
                            char** np = (char**)malloc(sizeof(char*) * (plen[a] + 1));
                            // 子路径必须拥有自己的字符串副本，否则释放父路径会造成悬空指针
                            for (int t = 0; t < plen[a]; t++) np[t] = strdup(paths[a][t]);
                            np[plen[a]] = strdup(w);
                            newpaths[ncnt] = np; nplen[ncnt] = plen[a] + 1; ncnt++;
                        }
                    }
                }
                w[i] = saved;
            }
        }
        for (int k = 0; k < wordListSize; k++) if (added[k]) avail[k] = 0;
        free(added);

        // 释放上一层未被转移到结果的路径
        for (int a = 0; a < lcnt; a++) {
            if (plen[a] > 0) {
                for (int t = 0; t < plen[a]; t++) free(paths[a][t]);
                free(paths[a]);
            }
        }
        free(paths); free(plen);
        paths = newpaths; plen = nplen; lcnt = ncnt;
    }

    // 释放剩余层
    for (int a = 0; a < lcnt; a++) {
        for (int t = 0; t < plen[a]; t++) free(paths[a][t]);
        free(paths[a]);
    }
    free(paths); free(plen); free(avail);

    *returnSize = rcnt;
    *returnColumnSizes = rcol;
    return res;
}
