// 43. Multiply Strings
#include "common.h"

char* multiply(char* num1, char* num2) {
    // Python 版依赖任意精度整数。C 用逐位竖式乘法忠实还原乘积结果。
    int len1 = (int)strlen(num1), len2 = (int)strlen(num2);
    // 结果位数不超过 len1 + len2
    int* digits = (int*)calloc(len1 + len2, sizeof(int));
    for (int i = len1 - 1; i >= 0; i--) {
        for (int j = len2 - 1; j >= 0; j--) {
            int mul = (num1[i] - '0') * (num2[j] - '0');
            int p1 = i + j, p2 = i + j + 1;
            int sum = mul + digits[p2];
            digits[p2] = sum % 10;
            digits[p1] += sum / 10;
        }
    }
    int k = 0;
    while (k < len1 + len2 - 1 && digits[k] == 0) k++; // 去掉前导零
    int out_len = len1 + len2 - k;
    char* res = (char*)malloc(out_len + 1);
    for (int i = 0; i < out_len; i++) res[i] = (char)(digits[k + i] + '0');
    res[out_len] = '\0';
    free(digits);
    return res;
}
