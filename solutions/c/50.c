// 50. Pow(x, n)
#include "common.h"

// 快速幂：递归计算 x 的 n 次方
static double my_pow_rec(double x, long long n) {
    if (n < 0) {
        // 指数为负，取反并把基数换成 1/x
        n = -n;
        x = 1.0 / x;
    }
    if (n == 0) return 1.0; // 任何数的 0 次方都是 1
    double half = my_pow_rec(x, n / 2);
    // n 为偶数返回 half*half，否则再乘一个 x
    return (n % 2) ? x * half * half : half * half;
}

double myPow(double x, int n) {
    // 用 long long 承接，避免 n = INT_MIN 时取反溢出
    return my_pow_rec(x, (long long)n);
}
