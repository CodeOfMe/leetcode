// 816. Ambiguous Coordinates
#include "common.h"

// 合法整数：长度为 1，或长度大于 1 且首位不是 '0'
static bool properInt(const char *s, int len) {
    return (len > 1 && s[0] != '0') || len == 1;
}

// 合法小数：末位不是 '.' 或 '0'，且整数部分（前 i 个字符）是合法整数
static bool properFloat(const char *s, int len, int i) {
    char last = s[len - 1];
    return last != '.' && last != '0' && properInt(s, i);
}

static char **res;
static int resSize;

// 把 "(a, b)" 加入结果集，去重
static void addResult(const char *a, int la, const char *b, int lb) {
    int total = 2 + la + 2 + lb + 1; // "(" a ", " b ")"
    char *s = (char*)malloc(total + 1);
    int p = 0;
    s[p++] = '(';
    memcpy(s + p, a, la); p += la;
    s[p++] = ','; s[p++] = ' ';
    memcpy(s + p, b, lb); p += lb;
    s[p++] = ')'; s[p] = '\0';
    for (int i = 0; i < resSize; i++) {
        if (strcmp(res[i], s) == 0) { free(s); return; }
    }
    res[resSize++] = s;
}

char **ambiguousCoordinates(char *S, int *returnSize) {
    res = (char**)malloc(sizeof(char*) * 1024);
    resSize = 0;
    int n = (int)strlen(S);
    char *s = S + 1;        // 去掉首尾括号
    int slen = n - 2;

    for (int i = 0; i < slen; i++) {
        char *n1 = s;            int l1 = i + 1;
        char *n2 = s + i + 1;    int l2 = slen - (i + 1);
        bool p1 = properInt(n1, l1);
        bool p2 = properInt(n2, l2);
        if (p1 && p2) addResult(n1, l1, n2, l2);

        for (int j = 0; j < l1; j++) {
            for (int k = 0; k < l2; k++) {
                // n1f = n1[:j+1] + "." + n1[j+1:]
                char n1f[16]; int l1f = l1 + 1;
                memcpy(n1f, n1, j + 1);
                n1f[j + 1] = '.';
                memcpy(n1f + j + 2, n1 + j + 1, l1 - (j + 1));
                // n2f = n2[:k+1] + "." + n2[k+1:]
                char n2f[16]; int l2f = l2 + 1;
                memcpy(n2f, n2, k + 1);
                n2f[k + 1] = '.';
                memcpy(n2f + k + 2, n2 + k + 1, l2 - (k + 1));

                bool p1f = properFloat(n1f, l1f, j + 1);
                bool p2f = properFloat(n2f, l2f, k + 1);
                if (p1f && p2f) addResult(n1f, l1f, n2f, l2f);
                if (p1f && p2)  addResult(n1f, l1f, n2, l2);
                if (p1 && p2f)  addResult(n1, l1, n2f, l2f);
            }
        }
    }
    *returnSize = resSize;
    return res;
}
