// 866. Prime Palindrome
#include "common.h"

// 判断一个数是否为质数
static bool isPrime(int x) {
    if (x < 2 || x % 2 == 0) return x == 2;
    int r = (int)sqrt((double)x);
    for (int i = 3; i <= r; i += 2)
        if (x % i == 0) return false;
    return true;
}

// 10^d，d>=0
static int ipow10(int d) {
    int r = 1;
    for (int i = 0; i < d; i++) r *= 10;
    return r;
}

// 求 >=N 的最小回文质数：由前半段 x 生成回文 y = str(x) + reverse(str(x) 去掉末位)
int primePalindrome(int N) {
    if (N >= 8 && N <= 11) return 11; // 特殊情况
    int d = 0, t = N;
    while (t >= 10) { t /= 10; d++; } // N 的位数 = d+1
    int start = ipow10((d + 1) / 2);  // 10^(len(str(N))//2)
    for (int x = start; x < 100000; x++) {
        // 由 x 构造回文：去掉末位后反转拼接到 x 后面
        int y = x, tx = x / 10;
        while (tx > 0) { y = y * 10 + tx % 10; tx /= 10; }
        if (y >= N && isPrime(y)) return y;
    }
    return -1;
}
