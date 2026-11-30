// 974. Subarray Sums Divisible by K
#include "common.h"

// 前缀和取模计数。注意 Python 的 % 对负数返回非负，这里手动取正余数。
int subarraysDivByK(int* A, int ASize, int K) {
    int* cnt = (int*)calloc(K, sizeof(int));
    int res = 0, sm = 0;
    cnt[0] = 1;
    for (int t = 0; t < ASize; t++) {
        sm = ((sm + A[t]) % K + K) % K; // 与 Python 取模对齐（非负）
        cnt[sm] += 1;
        res += cnt[sm] - 1;
    }
    free(cnt);
    return res;
}
