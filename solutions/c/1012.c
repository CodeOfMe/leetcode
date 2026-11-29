// 1012. Numbers With Repeated Digits
#include "common.h"

// 判断 n 的十进制是否含重复数字
static bool has_repeated(int n) {
    int cnt[10] = {0};
    if (n == 0) return false;
    while (n > 0) {
        int d = n % 10;
        cnt[d] += 1;
        if (cnt[d] > 1) return true;
        n /= 10;
    }
    return false;
}

// 排列数 P(n, k)
static int permutation(int n, int k) {
    int prod = 1;
    for (int i = 0; i < k; i++) prod *= (n - i);
    return prod;
}

// 恰好 n 位且无重复数字（不以 0 开头）的个数，n >= 1
static int n_digit_no_repeat(int n) {
    if (n == 1) return 9;
    return 9 * permutation(9, n - 1);
}

int numDupDigitsAtMostN(int N) {
    // 取十进制各位数字
    int digits[16];
    int nd = 0;
    if (N == 0) {
        digits[nd++] = 0;
    } else {
        int tmp = N;
        int rev[16], rn = 0;
        while (tmp > 0) { rev[rn++] = tmp % 10; tmp /= 10; }
        for (int i = rn - 1; i >= 0; i--) digits[nd++] = rev[i];
    }
    int n_digit = nd;
    int result = N - 1; // 初始：小于 N 的非重复数个数
    for (int i = 1; i < n_digit; i++) result -= n_digit_no_repeat(i);
    int prefix = 0;
    for (int i = 0; i < n_digit; i++) {
        int start = (i == 0 && digits[i] > 0) ? 1 : 0;
        for (int j = start; j < digits[i]; j++) {
            if (has_repeated(prefix * 10 + j)) continue;
            result -= permutation(9 - i, n_digit - 1 - i);
        }
        prefix = prefix * 10 + digits[i];
    }
    return result + (has_repeated(N) ? 1 : 0);
}
