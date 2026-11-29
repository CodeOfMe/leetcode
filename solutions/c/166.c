// 166. Fraction to Recurring Decimal
#include "common.h"

// 将分数转换为小数形式。用 long long 防止 INT_MIN 取绝对值/相乘溢出（Python 用任意精度）。
char* fractionToDecimal(int numerator, int denominator) {
    long long n = numerator, d = denominator;
    // 结果缓冲区，足够容纳循环节
    int cap = 256, len = 0;
    char* res = (char*)malloc(cap);
    #define PUSH(ch) do { if (len + 1 >= cap) { cap *= 2; res = (char*)realloc(res, cap); } res[len++] = (ch); } while (0)

    // 根据符号决定是否需要负号（用异或判断，避免 n*d 溢出）
    if ((n < 0) ^ (d < 0)) PUSH('-');
    if (n < 0) n = -n;
    if (d < 0) d = -d;

    // 整数部分
    long long ip = n / d;
    char tmp[32]; int tl = snprintf(tmp, sizeof(tmp), "%lld", ip);
    for (int i = 0; i < tl; i++) PUSH(tmp[i]);
    n %= d;
    if (n == 0) { res[len] = '\0'; return res; }

    // 小数部分
    PUSH('.');

    // 记录出现循环的余数及其在 res 中的位置（线性表，忠实还原 Python 的 dict）
    int mcap = 64, mlen = 0;
    long long* mkey = (long long*)malloc(sizeof(long long) * mcap);
    int* mval = (int*)malloc(sizeof(int) * mcap);
    #define FIND(k) ({ int r = -1; for (int i = 0; i < mlen; i++) if (mkey[i] == (k)) { r = mval[i]; break; } r; })
    #define PUT(k, v) do { if (mlen >= mcap) { mcap *= 2; mkey = (long long*)realloc(mkey, sizeof(long long) * mcap); mval = (int*)realloc(mval, sizeof(int) * mcap); } mkey[mlen] = (k); mval[mlen] = (v); } while (0)

    PUT(n, len);
    while (n) {
        n *= 10;
        PUSH('0' + (char)(n / d));
        n %= d;
        int pos = FIND(n);
        if (pos != -1) {
            // 再次出现相同余数，进入循环：在 pos 处插入 '('，末尾加 ')'
            if (len + 2 >= cap) { cap += 2; res = (char*)realloc(res, cap); }
            for (int i = len; i > pos; i--) res[i + 1] = res[i];
            res[pos] = '(';
            len++;
            PUSH(')');
            break;
        }
        PUT(n, len);
    }
    res[len] = '\0';
    free(mkey); free(mval);
    return res;
}
