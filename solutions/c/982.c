// 982. Triples with Bitwise AND Equal To Zero
#include "common.h"

int countTriplets(int* A, int ASize) {
    // 统计所有 a & b 的结果出现次数（元素范围 < 2^15，结果也在该范围）
    int* cnt = (int*)calloc(32768, sizeof(int));
    for (int a = 0; a < ASize; a++)
        for (int b = 0; b < ASize; b++)
            cnt[A[a] & A[b]]++;
    // 对每个 a 与每个出现过的 k，若 a & k == 0 则累加计数
    long long ans = 0;
    for (int a = 0; a < ASize; a++)
        for (int k = 0; k < 32768; k++)
            if (cnt[k] && (A[a] & k) == 0) ans += cnt[k];
    free(cnt);
    return (int)ans;
}
