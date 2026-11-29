// 844. Backspace String Compare
#include "common.h"

// 辅助函数：构建新字符串，忽略删除标记 '#'，返回长度
static int construct(const char* s, char* out) {
    int m = 0;
    for (int i = 0; s[i]; i++) {
        if (s[i] == '#' && m > 0) {
            m--;                 // 退格
        } else if (s[i] != '#') {
            out[m++] = s[i];     // 普通字符入栈
        }
    }
    return m;
}

// 比较两个字符串在执行删除操作后是否相等
bool backspaceCompare(char* S, char* T) {
    int ns = (int)strlen(S), nt = (int)strlen(T);
    char* a = (char*)malloc(ns + 1);
    char* b = (char*)malloc(nt + 1);
    int la = construct(S, a);
    int lb = construct(T, b);
    bool ok = (la == lb) && (memcmp(a, b, la) == 0);
    free(a); free(b);
    return ok;
}
