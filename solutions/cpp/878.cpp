// 878. Nth Magical Number
#include "common.h"

class Solution {
    long long gcd(long long a, long long b) {
        while (b) { long long t = a % b; a = b; b = t; }
        return a;
    }
    // num 中 A 或 B 的倍数个数（容斥，减去 lcm 的倍数）
    long long count(long long num, long long A, long long B, long long C) {
        return num / A + num / B - num / C;
    }
public:
    int nthMagicalNumber(int n, int a, int b) {
        long long N = n, A = a, B = b;
        long long C = A * B / gcd(A, B);   // 最小公倍数
        long long l = 2, r = LLONG_MAX;    // 2 ** 63 - 1
        while (l < r) {
            long long mid = l + (r - l) / 2;   // 避免 l+r 溢出
            if (count(mid, A, B, C) < N) l = mid + 1;
            else r = mid;
        }
        return (int)(l % 1000000007LL);
    }
};
