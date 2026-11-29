// 899. Orderly Queue
#include "common.h"

static int cmpChar(const void* a, const void* b) {
    return *(const char*)a - *(const char*)b;
}

char* orderlyQueue(char* S, int K) {
    int n = (int)strlen(S);
    char* res = (char*)malloc(n + 1);
    if (K > 1) {                                        // K>1 可任意重排，直接排序
        memcpy(res, S, n + 1);
        qsort(res, n, 1, cmpChar);
        return res;
    }
    // K==1：在所有旋转串中取字典序最小
    strcpy(res, S);
    char* rot = (char*)malloc(n + 1);
    for (int i = 1; i < n; i++) {
        memcpy(rot, S + i, n - i);                      // S[i:] + S[:i]
        memcpy(rot + (n - i), S, i);
        rot[n] = '\0';
        if (strcmp(rot, res) < 0) strcpy(res, rot);
    }
    free(rot);
    return res;
}
