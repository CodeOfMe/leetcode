// 937. Reorder Log Files
#include "common.h"

// 字母日志在前并按 (空格后的内容, 标识符) 排序，数字日志保持原顺序在后。
static char** g_logs;

static int cmpLetter(const void* a, const void* b) {
    int ia = *(const int*)a, ib = *(const int*)b;
    const char* sa = g_logs[ia];
    const char* sb = g_logs[ib];
    const char* pa = strchr(sa, ' ');
    const char* pb = strchr(sb, ' ');
    // 先比较空格之后的内容（含空格）
    int c = strcmp(pa, pb);
    if (c != 0) return c;
    // 再比较标识符部分
    int la = (int)(pa - sa), lb = (int)(pb - sb);
    int m = la < lb ? la : lb;
    for (int i = 0; i < m; i++) {
        if (sa[i] != sb[i]) return sa[i] - sb[i];
    }
    return la - lb;
}

char** reorderLogFiles(char** logs, int logsSize, int* returnSize) {
    g_logs = logs;
    int* idx = (int*)malloc(sizeof(int) * logsSize);
    int nl = 0;
    // 先收集字母日志（空格后首字符为字母）
    for (int i = 0; i < logsSize; i++) {
        char* sp = strchr(logs[i], ' ');
        char c = sp[1];
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) idx[nl++] = i;
    }
    qsort(idx, nl, sizeof(int), cmpLetter);
    char** res = (char**)malloc(sizeof(char*) * logsSize);
    int k = 0;
    for (int i = 0; i < nl; i++) res[k++] = logs[idx[i]];
    // 数字日志（空格后首字符为数字）保持原顺序
    for (int i = 0; i < logsSize; i++) {
        char* sp = strchr(logs[i], ' ');
        char c = sp[1];
        if (c >= '0' && c <= '9') res[k++] = logs[i];
    }
    free(idx);
    *returnSize = k;
    return res;
}
