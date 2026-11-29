// 831. Masking Personal Information
#include "common.h"

char* maskPII(char* s) {
    int n = (int)strlen(s);
    // 先整体转小写（Python 是 lower 之后再判断/切分）
    char* low = (char*)malloc(n + 1);
    for (int i = 0; i < n; i++) {
        char c = s[i];
        low[i] = (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c;
    }
    low[n] = '\0';

    char* out = (char*)malloc(n + 32);
    char* at = strchr(low, '@');
    if (at) {
        // 邮箱：首字母 + 五个星号 + 名字末字母 + '@' + 域名
        int nameLen = (int)(at - low);
        out[0] = low[0];
        memset(out + 1, '*', 5);
        out[6] = low[nameLen - 1];
        out[7] = '@';
        strcpy(out + 8, at + 1);
        free(low);
        return out;
    }
    // 电话：只提取数字
    char* digits = (char*)malloc(n + 1);
    int dn = 0;
    for (int i = 0; i < n; i++)
        if (low[i] >= '0' && low[i] <= '9') digits[dn++] = low[i];
    int p = 0;
    if (dn > 10) {
        out[p++] = '+';
        for (int t = 0; t < dn - 10; t++) out[p++] = '*';
        out[p++] = '-';
    }
    strcpy(out + p, "***-***-");
    p += 8;
    strncpy(out + p, digits + dn - 4, 4);
    p += 4;
    out[p] = '\0';
    free(low);
    free(digits);
    return out;
}
