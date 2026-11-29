// 14. Longest Common Prefix
#include "common.h"

char* longestCommonPrefix(char** strs, int strsSize) {
    char* res = (char*)malloc(201);
    int j = 0;
    while (strsSize > 0) {
        int ok = 1;
        for (int i = 1; i < strsSize; i++) {
            // 任一串长度不足 j+1，或该位置字符与前一串不等，则停止
            if (strs[i][j] == '\0' || strs[i][j] != strs[i - 1][j]) { ok = 0; break; }
        }
        if (!ok) break;
        if (strs[0][j] == '\0') break;
        j++;
    }
    strncpy(res, strsSize ? strs[0] : "", j);
    res[j] = '\0';
    return res;
}
