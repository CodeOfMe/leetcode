// 8. String to Integer (atoi)
#include "common.h"

// 忠实还原 python：去掉前导空白，匹配可选符号后的连续数字，再按 32 位范围截断
int myAtoi(char* s) {
    int i = 0;
    while (s[i] && (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' ||
                    s[i] == '\r' || s[i] == '\v' || s[i] == '\f')) i++;  // str.lstrip()
    int sign = 1;
    if (s[i] == '+' || s[i] == '-') {   // 可选符号
        if (s[i] == '-') sign = -1;
        i++;
    }
    long long val = 0;
    while (s[i] >= '0' && s[i] <= '9') {
        val = val * 10 + (s[i] - '0');
        if (sign == 1 && val > INT_MAX) return INT_MAX;    // 上界截断
        if (sign == -1 && -val < INT_MIN) return INT_MIN;  // 下界截断
        i++;
    }
    return (int)(sign * val);
}
