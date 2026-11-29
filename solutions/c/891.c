// 891. Sum of Subsequence Widths
#include "common.h"

static int cmpInt(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int sumSubseqWidths(int* A, int ASize) {
    qsort(A, ASize, sizeof(int), cmpInt);                  // 排序
    const long long MOD = 1000000007LL;
    long long res = 0;
    for (int i = 0; i < ASize; i++) {
        res *= 2;                                          // res *= 2
        res -= A[i];                                       // res -= A[i]
        res += A[ASize - 1 - i];                           // res += A[~i]
        res %= MOD;
    }
    res %= MOD; if (res < 0) res += MOD;                   // Python 取模非负
    return (int)res;
}
