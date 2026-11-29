// 1175. Prime Arrangements
#include "common.h"
class Solution {
public:
    long long fact(int x) {
        long long r = 1, MOD = 1000000007LL;
        for (int i = 2; i <= x; i++) r = r * i % MOD;
        return r;
    }
    int numPrimeArrangements(int n) {
        vector<int> primes = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97};
        // 对应 Python 的 bisect(primes, n)：<= n 的质数个数
        int cnt = upper_bound(primes.begin(), primes.end(), n) - primes.begin();
        long long MOD = 1000000007LL;
        return (int)(fact(cnt) * fact(n - cnt) % MOD);
    }
};
