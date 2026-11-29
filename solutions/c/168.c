// 168. Excel Sheet Column Title
#include "common.h"

// 将整数 n 转换为对应的 Excel 列标题（1->A, 26->Z, 27->AA ...）
char* convertToTitle(int n) {
    int cap = 32, len = 0;
    char* res = (char*)malloc(cap);
    // 当 n 大于 0 时持续转换
    while (n > 0) {
        if (n % 26 == 0) {
            // n 模 26 等于 0，当前位为 'Z'
            res[len++] = 'Z';
            n = (n / 26) - 1;
        } else {
            // 否则计算当前字符
            res[len++] = (char)((n % 26) + ('A' - 1));
            n = n / 26;
        }
        if (len + 1 >= cap) { cap *= 2; res = (char*)realloc(res, cap); }
    }
    // 反转字符串以获得正确的列标题
    for (int i = 0; i < len / 2; i++) {
        char t = res[i]; res[i] = res[len - 1 - i]; res[len - 1 - i] = t;
    }
    res[len] = '\0';
    return res;
}
