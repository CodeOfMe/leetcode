// 1175. Prime Arrangements
import java.util.*;
class Solution {
    long fact(int x) {
        long r = 1, MOD = 1000000007L;
        for (int i = 2; i <= x; i++) r = r * i % MOD;
        return r;
    }
    public int numPrimeArrangements(int n) {
        int[] primes = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97};
        // 对应 Python 的 bisect(primes, n)：<= n 的质数个数
        int cnt = upperBound(primes, n);
        long MOD = 1000000007L;
        return (int)(fact(cnt) * fact(n - cnt) % MOD);
    }
    int upperBound(int[] a, int x) {
        int lo = 0, hi = a.length;
        while (lo < hi) { int m = (lo + hi) / 2; if (a[m] <= x) lo = m + 1; else hi = m; }
        return lo;
    }
}
