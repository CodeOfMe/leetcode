// 992. Subarrays with K Different Integers
#include "common.h"

// 统计最多 K 种不同整数的子数组数
static int atMostK(int* A, int ASize, int K) {
    int count[20001];
    for (int i = 0; i <= 20000; i++) count[i] = 0;
    int res = 0, i = 0;
    for (int j = 0; j < ASize; j++) {
        if (count[A[j]] == 0) K -= 1;
        count[A[j]] += 1;
        while (K < 0) {
            count[A[i]] -= 1;
            if (count[A[i]] == 0) K += 1;
            i += 1;
        }
        res += j - i + 1;
    }
    return res;
}

int subarraysWithKDistinct(int* A, int ASize, int K) {
    // 恰好 K 种 = 最多 K 种 - 最多 K-1 种
    return atMostK(A, ASize, K) - atMostK(A, ASize, K - 1);
}
