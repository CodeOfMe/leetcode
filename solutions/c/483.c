// 483. Smallest Good Base
#include "common.h"

// n 的字符串转整数；对 m 从 log2(n) 递减，k = floor(n^(1/m))，
// 检查等比求和 (k^(m+1)-1)/(k-1) 是否等于 n，命中即返回 k；否则返回 n-1
static long long ipow(long long base, int exp) {
    long long r = 1;
    for (int i = 0; i < exp; i++) r *= base;
    return r;
}

char* smallestGoodBase(char* n) {
    long long N = strtoll(n, NULL, 10);
    char* out = (char*)malloc(sizeof(char) * 32);
    int maxm = (int)(log((double)N) / log(2.0));
    for (int m = maxm; m >= 2; m--) {
        long long k = (long long)pow((double)N, 1.0 / m);
        if (k < 2) continue;
        // 校正浮点误差：尝试 k-1, k, k+1
        for (long long kk = k - 1; kk <= k + 1; kk++) {
            if (kk < 2) continue;
            long long num = ipow(kk, m + 1) - 1;
            long long den = kk - 1;
            if (den > 0 && num % den == 0 && num / den == N) {
                sprintf(out, "%lld", kk);
                return out;
            }
        }
    }
    sprintf(out, "%lld", N - 1);
    return out;
}
