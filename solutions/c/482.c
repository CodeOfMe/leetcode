// 482. License Key Formatting
#include "common.h"

// 去掉 '-'，转大写并反转，再每 K 个字符插入 '-'，最后再反转回来
char* licenseKeyFormatting(char* S, int K) {
    int n = (int)strlen(S);
    char* t = (char*)malloc(sizeof(char) * (n + 1));
    int m = 0;
    for (int i = 0; i < n; i++) {
        if (S[i] != '-') {
            char c = S[i];
            if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
            t[m++] = c;
        }
    }
    // 反转 t（对应 Python 的 [::-1]）
    for (int i = 0, j = m - 1; i < j; i++, j--) { char c = t[i]; t[i] = t[j]; t[j] = c; }
    // 每 K 个插入 '-'，再反转得到结果
    int groups = (m + K - 1) / K;
    int outlen = m + (groups > 0 ? groups - 1 : 0);
    char* out = (char*)malloc(sizeof(char) * (outlen + 1));
    int p = 0;
    for (int i = 0; i < m; i += K) {
        if (i) out[p++] = '-';
        int end = i + K < m ? i + K : m;
        for (int j = i; j < end; j++) out[p++] = t[j];
    }
    out[p] = '\0';
    // 反转回来
    for (int i = 0, j = p - 1; i < j; i++, j--) { char c = out[i]; out[i] = out[j]; out[j] = c; }
    free(t);
    return out;
}
