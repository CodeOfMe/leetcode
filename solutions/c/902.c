// 902. Numbers At Most N Given Digit Set
#include "common.h"

static int ipow(int base, int exp) { int r = 1; for (int i = 0; i < exp; i++) r *= base; return r; }

int atMostNGivenDigitSet(char** D, int DSize, int N) {
    char s[16];
    sprintf(s, "%d", N);                                   // str(N)
    int l = (int)strlen(s);
    int d = DSize;
    int cnt = 0;
    for (int i = 1; i < l; i++)                            // 位数严格小于 N 的组合
        cnt += ipow(d, i);
    for (int i = 0; i < l; i++) {
        int less = 0;                                      // D 中比 s[i] 小的数字个数
        for (int k = 0; k < d; k++) if (D[k][0] < s[i]) less++;
        cnt += less * ipow(d, l - i - 1);                  // 该位取更小数字
        int inD = 0;                                       // s[i] 是否在 D 中
        for (int k = 0; k < d; k++) if (D[k][0] == s[i]) inD = 1;
        if (!inD) break;                                   // 无法匹配则停止
        if (i == l - 1) cnt += 1;                          // 完全等于 N
    }
    return cnt;
}
