// 71. Simplify Path
#include "common.h"

// 用栈处理目录段
char* simplifyPath(char* path) {
    int len = (int)strlen(path);
    char** stack = (char**)malloc(sizeof(char*) * len);
    int top = 0;
    char* tmp = (char*)malloc(sizeof(char) * (len + 1));

    int i = 0;
    while (i <= len) {
        int j = i;
        while (j < len && path[j] != '/') j++;
        int seglen = j - i;
        if (seglen == 2 && path[i] == '.' && path[i + 1] == '.') {
            if (top > 0) top--;
        } else if (!(seglen == 1 && path[i] == '.') && seglen > 0) {
            memcpy(tmp, path + i, seglen);
            tmp[seglen] = '\0';
            stack[top++] = strdup(tmp);
        }
        i = j + 1;
    }

    int out = 1;
    for (int k = 0; k < top; k++) out += 1 + (int)strlen(stack[k]);
    char* res = (char*)malloc(sizeof(char) * (out + 1));
    int p = 0;
    res[p++] = '/';
    for (int k = 0; k < top; k++) {
        strcpy(res + p, stack[k]); p += (int)strlen(stack[k]);
        if (k < top - 1) res[p++] = '/';
        free(stack[k]);
    }
    res[p] = '\0';
    free(stack); free(tmp);
    return res;
}
