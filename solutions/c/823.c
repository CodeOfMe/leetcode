// 823. Binary Trees With Factors
#include "common.h"

// 排序后，对每个根 num 找出因子对 (n, num/n)，DP 累加子树组合数。
// trees[num] = 1 + sum(trees[fac] * trees[num/fac])，结果取模 1e9+7。
static int cmp_int(const void* a, const void* b) {
    return (*(const int*)a) - (*(const int*)b);
}

int numFactoredBinaryTrees(int* A, int ASize) {
    qsort(A, ASize, sizeof(int), cmp_int);
    const long long MOD = 1000000007LL;

    // 用线性表存 (value, trees)，A 已排序便于查找
    long long trees[1000];
    for (int i = 0; i < ASize; i++) trees[i] = 1;

    long long res = 0;
    for (int i = 0; i < ASize; i++) {
        int num = A[i];
        for (int j = 0; j < i; j++) {
            int n = A[j];
            if (num % n == 0) {
                int other = num / n;
                // 在 A[0..i-1] 里二分查找 other
                int lo = 0, hi = i - 1, pos = -1;
                while (lo <= hi) {
                    int mid = (lo + hi) / 2;
                    if (A[mid] == other) { pos = mid; break; }
                    else if (A[mid] < other) lo = mid + 1;
                    else hi = mid - 1;
                }
                if (pos >= 0) {
                    trees[i] = (trees[i] + trees[j] * trees[pos]) % MOD;
                }
            }
        }
        res = (res + trees[i]) % MOD;
    }
    return (int)res;
}
