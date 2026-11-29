// 923. 3Sum With Multiplicity
#include "common.h"

static const long long MOD_923 = 1000000007LL;

// 统计每个元素出现次数，枚举两个值的组合计算满足目标和的三元组数量
int threeSumMulti(int* A, int ASize, int target) {
    // LeetCode 约束 A[i] 在 [0,100)，用计数数组模拟 Counter
    long long cnt[200];
    for (int i = 0; i < 200; i++) cnt[i] = 0;
    int keys[200]; int nk = 0;
    for (int i = 0; i < ASize; i++) {
        if (cnt[A[i]] == 0) keys[nk++] = A[i];
        cnt[A[i]]++;
    }
    long long res = 0;
    for (int a = 0; a < nk; a++) {
        for (int b = a; b < nk; b++) {
            int i = keys[a], j = keys[b];
            int k = target - i - j;
            if (i == j && j == k) {
                // 三个相同：C(n,3) = n(n-1)(n-2)/6
                long long c = cnt[i];
                res += c * (c - 1) * (c - 2) / 6;
            } else if (i == j && j != k) {
                // 两同一异：C(n,2)*cnt[k]
                if (k < 0 || k > 199) continue;
                long long c = cnt[i];
                res += c * (c - 1) / 2 * cnt[k];
            } else if (k > i && k > j) {
                // 三个不同且 k 大于 i、j
                if (k < 0 || k > 199) continue;
                res += cnt[i] * cnt[j] * cnt[k];
            }
        }
    }
    return (int)(res % MOD_923);
}
