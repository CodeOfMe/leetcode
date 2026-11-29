// 927. Three Equal Parts
#include "common.h"

static int* threeEqualPartsHelper(int* A, int n, int* out) {
    int sm = 0;
    for (int i = 0; i < n; i++) sm += A[i];
    if (sm % 3) { out[0] = -1; out[1] = -1; return out; }
    int t = sm / 3;
    if (!t) { out[0] = 0; out[1] = n - 1; return out; }

    // breaks: 先放 0 占位，再依次记录 1 的下标
    int* breaks = (int*)malloc(sizeof(int) * (sm + 1));
    breaks[0] = 0;
    int bi = 1;
    for (int i = 0; i < n; i++) if (A[i]) breaks[bi++] = i;

    int i1 = breaks[1], j1 = breaks[t], i2 = breaks[t + 1], j2 = breaks[2 * t], i3 = breaks[2 * t + 1], j3 = breaks[3 * t];

    // 三段长度必须一致（对应 Python 切片比较）
    if (j1 - i1 != j2 - i2 || j2 - i2 != j3 - i3) {
        free(breaks); out[0] = -1; out[1] = -1; return out;
    }
    // 判断三段 [i1,j1] [i2,j2] [i3,j3] 是否完全相等
    int len = j1 - i1;   // 段长（含两端）
    for (int d = 0; d <= len; d++) {
        if (!(A[i1 + d] == A[i2 + d] && A[i2 + d] == A[i3 + d])) {
            free(breaks); out[0] = -1; out[1] = -1; return out;
        }
    }
    if (i2 - j1 < n - j3 || i3 - j2 < n - j3) {
        free(breaks); out[0] = -1; out[1] = -1; return out;
    }
    out[0] = j1 + n - j3 - 1;
    out[1] = j2 + n - j3;
    free(breaks);
    return out;
}

int* threeEqualParts(int* A, int ASize, int* returnSize) {
    int* out = (int*)malloc(sizeof(int) * 2);
    threeEqualPartsHelper(A, ASize, out);
    *returnSize = 2;
    return out;
}
