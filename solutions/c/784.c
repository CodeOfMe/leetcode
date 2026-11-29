// 784. Letter Case Permutation
#include "common.h"

// BFS：bfs 保存当前生成的所有大小写组合，逐字符扩展
char** letterCasePermutation(char* S, int* returnSize) {
    int n = (int)strlen(S);
    int cap = 1 << n;                       // 上界：全字母时 2^n 个组合
    char** bfs = (char**)malloc(sizeof(char*) * cap);
    int size = 1;
    bfs[0] = strdup("");

    for (int k = 0; k < n; k++) {
        char c = S[k];
        char** next = (char**)malloc(sizeof(char*) * cap);
        int nsize = 0;
        if (c >= '0' && c <= '9') {
            // 数字：直接追加到每个已有组合之后
            for (int i = 0; i < size; i++) {
                int len = (int)strlen(bfs[i]);
                char* t = (char*)malloc(len + 2);
                strcpy(t, bfs[i]); t[len] = c; t[len + 1] = 0;
                next[nsize++] = t;
                free(bfs[i]);
            }
        } else {
            char lo = (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c;
            char up = (c >= 'a' && c <= 'z') ? (char)(c - 'a' + 'A') : c;
            // 字母：生成小写与大写两种可能
            for (int i = 0; i < size; i++) {
                int len = (int)strlen(bfs[i]);
                char* t1 = (char*)malloc(len + 2);
                strcpy(t1, bfs[i]); t1[len] = lo; t1[len + 1] = 0;
                next[nsize++] = t1;
                char* t2 = (char*)malloc(len + 2);
                strcpy(t2, bfs[i]); t2[len] = up; t2[len + 1] = 0;
                next[nsize++] = t2;
                free(bfs[i]);
            }
        }
        free(bfs);
        bfs = next;
        size = nsize;
    }
    *returnSize = size;
    return bfs;
}
