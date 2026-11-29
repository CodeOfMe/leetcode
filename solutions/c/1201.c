// 1201. Ugly Number III
#include "common.h"

// 最大公约数
static long long gcd(long long a, long long b) {
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

// 二分查找第 n 个能被 a/b/c 任一整除的丑数
int nthUglyNumber(int n, int a, int b, int c) {
    long long A = a, B = b, C = c;
    long long ab = A * B / gcd(A, B);
    long long ac = A * C / gcd(A, C);
    long long bc = B * C / gcd(B, C);
    long long abc = ab * C / gcd(ab, C);

    long long l = 1, r = 2000000000LL;
    while (l < r) {
        long long mid = (l + r) / 2;
        long long cnt = mid / A + mid / B + mid / C - mid / ab - mid / ac - mid / bc + mid / abc;
        if (cnt < n) l = mid + 1; else r = mid;
    }
    return (int)l;
}
