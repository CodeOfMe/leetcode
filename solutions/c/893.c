// 893. Groups of Special-Equivalent Strings
#include "common.h"

static int cmpChar(const void* a, const void* b) {
    return *(const char*)a - *(const char*)b;
}
static int cmpStrPtr(const void* a, const void* b) {
    return strcmp(*(const char* const*)a, *(const char* const*)b);
}

int numSpecialEquivGroups(char** A, int ASize) {
    if (ASize == 0) return 0;
    char** keys = (char**)malloc(sizeof(char*) * ASize);
    for (int i = 0; i < ASize; i++) {
        int len = (int)strlen(A[i]);
        char* key = (char*)malloc(len + 1);
        int k = 0;
        for (int p = 0; p < len; p += 2) key[k++] = A[i][p];          // 偶数位字符
        qsort(key, k, 1, cmpChar);
        int m = k;
        for (int p = 1; p < len; p += 2) key[k++] = A[i][p];          // 奇数位字符
        qsort(key + m, k - m, 1, cmpChar);
        key[k] = '\0';
        keys[i] = key;
    }
    qsort(keys, ASize, sizeof(char*), cmpStrPtr);                     // 去重计数
    int groups = 1;
    for (int i = 1; i < ASize; i++)
        if (strcmp(keys[i], keys[i - 1]) != 0) groups++;
    for (int i = 0; i < ASize; i++) free(keys[i]);
    free(keys);
    return groups;
}
