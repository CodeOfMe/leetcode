// 504. Base 7
#include "common.h"

// 转 7 进制字符串。num==0 直接返回 "0"，负数记录前导负号后取绝对值循环取模。
char* convertToBase7(int num) {
    char* lead;
    if (num > 0) lead = "";
    else if (num == 0) lead = "0";
    else lead = "-";

    int n = num < 0 ? -num : num;
    int digits[64];
    int cnt = 0;
    char* res = (char*)malloc(64);
    while (n) {
        digits[cnt++] = n % 7;
        n /= 7;
    }
    int pos = 0;
    int len = (int)strlen(lead);
    strcpy(res, lead);
    pos = len;
    for (int i = cnt - 1; i >= 0; i--) res[pos++] = (char)('0' + digits[i]);
    res[pos] = '\0';
    return res;
}
