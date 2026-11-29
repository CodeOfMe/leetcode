// 1017. Convert to Base -2
#include "common.h"

// 负二进制转换：反复对 -2 取带余除法（Python divmod 语义：余数符号随除数），
// 余数为负时调整 n+=1, rem+=2。
char* baseNeg2(int n) {
    char* bits = (char*)malloc(sizeof(char) * 64);
    int cnt = 0;
    while (n != 0) {
        // Python divmod(n, -2)：q = floor(n / -2)，rem = n - q*(-2)
        int q = n / -2;
        int rem = n - q * -2;
        if (rem < 0) {
            q += 1;
            rem += 2;
        }
        bits[cnt++] = (char)('0' + rem);
        n = q;
    }
    if (cnt == 0) { bits[0] = '0'; cnt = 1; }
    char* res = (char*)malloc(sizeof(char) * (cnt + 1));
    for (int i = 0; i < cnt; i++) res[i] = bits[cnt - 1 - i]; // 反转
    res[cnt] = '\0';
    free(bits);
    return res;
}
