// 338. Counting Bits
#include "common.h"

// 计算 0 到 num 之间每个数的二进制表示中 1 的个数
int* countBits(int n, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * (n + 1));
    for (int i = 0; i <= n; i++) {
        // 统计 i 的二进制中 1 的个数
        int cnt = 0, x = i;
        while (x) { cnt += x & 1; x >>= 1; }
        res[i] = cnt;
    }
    *returnSize = n + 1;
    return res;
}
