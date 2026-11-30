// 415. Add Strings
#include "common.h"

// 从低位到高位逐位相加并处理进位，等价于 Python 里把字符串当作数值相加后转回字符串。
char* addStrings(char* num1, char* num2) {
    int l1 = (int)strlen(num1);
    int l2 = (int)strlen(num2);
    int len = (l1 > l2 ? l1 : l2) + 2;          // 预留进位与结尾 '\0'
    char* res = (char*)malloc(sizeof(char) * len);
    int i = l1 - 1, j = l2 - 1, carry = 0, k = 0;
    while (i >= 0 || j >= 0 || carry) {
        int d = carry;
        if (i >= 0) d += num1[i--] - '0';
        if (j >= 0) d += num2[j--] - '0';
        res[k++] = (char)('0' + (d % 10));
        carry = d / 10;
    }
    res[k] = '\0';
    // 目前是低位在前，反转成正常顺序
    for (int a = 0, b = k - 1; a < b; a++, b--) {
        char t = res[a]; res[a] = res[b]; res[b] = t;
    }
    return res;
}
