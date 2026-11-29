// 932. Beautiful Array
#include "common.h"

// 递归构造：前半部分由 N-N//2 的美丽数组映射而来，偶数在前奇数在后
static void beautifulHelper(int N, int* out, int* len) {
    if (N == 1) { out[(*len)++] = 1; return; }
    int tmp[10000]; int tlen = 0;
    beautifulHelper(N - N / 2, tmp, &tlen);
    // 偶数序列（不超过 N）
    for (int i = 0; i < tlen; i++) {
        int v = tmp[i] * 2;
        if (v <= N) out[(*len)++] = v;
    }
    // 奇数序列
    for (int i = 0; i < tlen; i++) {
        out[(*len)++] = tmp[i] * 2 - 1;
    }
}

int* beautifulArray(int n, int* returnSize) {
    int* out = (int*)malloc(sizeof(int) * n);
    int len = 0;
    beautifulHelper(n, out, &len);
    *returnSize = len;
    return out;
}
