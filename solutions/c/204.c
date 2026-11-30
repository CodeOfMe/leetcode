// 204. Count Primes
#include "common.h"

// 计算小于 n 的质数个数（埃拉托斯特尼筛法）
int countPrimes(int n) {
    // 如果 n 小于 2，直接返回 0
    if (n < 2) return 0;

    // 初始化布尔数组，标记每个索引是否为质数
    bool* is_prime = (bool*)malloc(sizeof(bool) * n);
    for (int i = 0; i < n; i++) is_prime[i] = true;
    is_prime[0] = is_prime[1] = false; // 0 和 1 不是质数，必须显式排除

    for (long long p = 2; p * p < n; p++) {
        // 如果 is_prime[p] 没有被标记为 false，则 p 是质数
        if (is_prime[p]) {
            // 标记 p 的倍数为合数
            for (long long i = p * p; i < n; i += p)
                is_prime[i] = false;
        }
    }

    // 统计数组中 true 的数量，即质数个数
    int count = 0;
    for (int i = 0; i < n; i++) if (is_prime[i]) count++;

    free(is_prime); // 中间临时数组要释放
    return count;
}
