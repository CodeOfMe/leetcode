// 833. Find And Replace in String
#include "common.h"

char* findReplaceString(char* s, int* indices, int indicesSize, char** sources, int sourcesSize, char** targets, int targetsSize) {
    int n = (int)strlen(s);
    // dic: 起始位置 -> (源串, 目标串)，等价于 Python 里的字典
    char** src = (char**)calloc((size_t)n + 1, sizeof(char*));
    char** tgt = (char**)calloc((size_t)n + 1, sizeof(char*));
    for (int i = 0; i < indicesSize; i++) {
        int pos = indices[i];
        if (pos < n && strncmp(s + pos, sources[i], strlen(sources[i])) == 0) {
            src[pos] = sources[i];
            tgt[pos] = targets[i];
        }
    }
    int tot = n;
    for (int i = 0; i < targetsSize; i++) tot += (int)strlen(targets[i]);
    char* res = (char*)malloc((size_t)tot + 1);
    int p = 0, j = 0;
    while (j < n) {
        if (src[j]) {
            int tl = (int)strlen(tgt[j]);
            memcpy(res + p, tgt[j], tl);
            p += tl;
            j += (int)strlen(src[j]);  // 跳过被替换掉的源串
        } else {
            res[p++] = s[j++];
        }
    }
    res[p] = '\0';
    free(src);
    free(tgt);
    return res;
}
