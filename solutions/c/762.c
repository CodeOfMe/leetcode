// 762. Prime Number of Set Bits in Binary Representation
#include "common.h"

// 统计区间 [L,R] 内二进制表示中 1 的个数为素数的整数个数。
// 忠实还原 Python：每轮同时检查 L 与 R，再 L++、R--（当 L==R 时会重复计数）。
static int popcount_int(int x) {
    int c = 0;
    while (x) { c += x & 1; x >>= 1; }
    return c;
}

int countPrimeSetBits(int left, int right) {
    // 素数集合（1..20 内的素数）
    bool prime[21] = {0,0,1,1,0,1,0,1,0,0,0,1,0,1,0,0,0,1,0,1,0};
    int count = 0;
    int L = left, R = right;
    while (L <= R) {
        if (prime[popcount_int(L)]) count++;
        if (prime[popcount_int(R)]) count++;
        L++;
        R--;
    }
    return count;
}
