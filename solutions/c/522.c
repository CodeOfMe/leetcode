// 522. Longest Uncommon Subsequence II
#include "common.h"

// 判断 s 是否为 t 的子序列
static bool isSubseq(const char* s, const char* t) {
    int i = 0, ls = (int)strlen(s);
    if (ls == 0) return true;
    for (; *t; t++) {
        if (*t == s[i]) {
            i++;
            if (i == ls) return true;
        }
    }
    return false;
}

// 按长度降序、长度相同按字典序升序排序
static int cmpStr(const void* pa, const void* pb) {
    const char* a = *(const char**)pa;
    const char* b = *(const char**)pb;
    int la = (int)strlen(a), lb = (int)strlen(b);
    if (la != lb) return lb - la;        // 长度降序
    return strcmp(a, b);                 // 字典序升序
}

int findLUSlength(char** strs, int strsSize) {
    // 复制指针数组以便排序，不改动入参
    char** arr = (char**)malloc(sizeof(char*) * strsSize);
    for (int i = 0; i < strsSize; i++) arr[i] = strs[i];
    qsort(arr, strsSize, sizeof(char*), cmpStr);

    // 按长度降序检查每个字符串是否是其他任何字符串的子序列
    for (int s = 0; s < strsSize; s++) {
        int cnt = 0;
        for (int t = 0; t < strsSize; t++)
            if (isSubseq(arr[s], arr[t])) cnt++;
        if (cnt == 1) {                 // 只有自身包含它，即为非公共子序列
            int res = (int)strlen(arr[s]);
            free(arr);
            return res;
        }
    }
    free(arr);
    return -1;
}
