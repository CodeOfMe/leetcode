// 440. Kth Smallest in Lexicographical Order
#include "common.h"

// 字典序第 k 小：cur 从 1 开始，统计 [cur, cur+1) 字典序前缀下的节点数 steps，
// 若 steps <= k 则跳过整个前缀 (cur+=1)，否则进入下一层 (cur*=10)。
// 用 long long 防止 n1*10 溢出。
static long long calSteps(long long n, long long n1, long long n2) {
    long long steps = 0;
    while (n1 <= n) {
        long long hi = n + 1 < n2 ? n + 1 : n2;
        steps += hi - n1;
        n1 *= 10;
        n2 *= 10;
    }
    return steps;
}

int findKthNumber(int n, int k) {
    long long cur = 1;
    long long kk = (long long)k - 1;
    while (kk) {
        long long steps = calSteps(n, cur, cur + 1);
        if (steps <= kk) {
            cur += 1;
            kk -= steps;
        } else {
            cur *= 10;
            kk -= 1;
        }
    }
    return (int)cur;
}
