// 918. Maximum Sum Circular Subarray
#include "common.h"

// 环形子数组最大和：枚举穿过环形边界的子数组 = 前缀和 + 右侧最大后缀和
int maxSubarraySumCircular(int* A, int ASize) {
    int n = ASize;
    long long* rMx = (long long*)malloc(sizeof(long long) * (n + 1));
    for (int i = 0; i <= n; i++) rMx[i] = LLONG_MIN;
    long long lMn = LLONG_MAX, res = LLONG_MIN;
    long long lSm = 0, rSm = 0, preSm = 0;

    // 从右向左前缀和，rMx[i] = 从 i 开始的最大后缀和
    for (int i = n - 1; i >= 0; i--) {
        rSm += A[i];
        rMx[i] = rMx[i + 1] > rSm ? rMx[i + 1] : rSm;
    }
    for (int i = 0; i < n; i++) {
        preSm += A[i];
        if (lSm < lMn) lMn = lSm;            // 最小子数组和（用于环形情形）
        long long t = preSm > res ? preSm : res;
        if (preSm - lMn > t) t = preSm - lMn;
        if (preSm + rMx[i + 1] > t) t = preSm + rMx[i + 1];
        res = t;
        lSm += A[i];
    }
    free(rMx);
    return (int)res;
}
