// 1175. Prime Arrangements
#include "common.h"

// 小于 100 的质数表，二分确定 <= n 的质数个数 cnt，答案 = cnt! * (n-cnt)! mod 1e9+7
static int primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97};

static long long fact(int x) {
    long long r = 1, MOD = 1000000007LL;
    for (int i = 2; i <= x; i++) r = r * i % MOD;
    return r;
}

int numPrimeArrangements(int n) {
    // 对应 Python 的 bisect(primes, n)：第一个 > n 的位置即为 <= n 的个数
    int lo = 0, hi = 25;
    while (lo < hi) { int m = (lo + hi) / 2; if (primes[m] <= n) lo = m + 1; else hi = m; }
    int cnt = lo;
    long long MOD = 1000000007LL;
    return (int)(fact(cnt) * fact(n - cnt) % MOD);
}
