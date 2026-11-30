// 972. Equal Rational Numbers
#include "common.h"

// 把循环小数中的循环节展开 20 次后截取前 20 个字符再转 double 比较，
// 与 Python 的 float(s[:20]) 处理一致。
static double parse(const char* s) {
    const char* p = strchr(s, '(');
    char buf[512];
    int n = 0;
    if (p) {
        int i = (int)(p - s);
        for (int k = 0; k < i; k++) buf[n++] = s[k];      // s[:i]
        for (int r = 0; r < 20; r++)                       // s[i+1:-1] * 20
            for (int k = i + 1; k < (int)strlen(s) - 1; k++) buf[n++] = s[k];
        buf[n] = '\0';
    } else {
        strcpy(buf, s);
        n = (int)strlen(s);
    }
    char first[21];
    int m = n < 20 ? n : 20;                               // buf[:20]
    for (int k = 0; k < m; k++) first[k] = buf[k];
    first[m] = '\0';
    return strtod(first, NULL);
}

bool isRationalEqual(char* s, char* t) {
    return parse(s) == parse(t);
}
