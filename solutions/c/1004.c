// 1004. Max Consecutive Ones III
#include "common.h"

int longestOnes(int* A, int ASize, int K) {
    // 初始化零的位置列表，包括边界值 -1 和 len(A)
    int* zeros = (int*)malloc(sizeof(int) * (ASize + 2));
    int m = 0;
    zeros[m++] = -1;
    for (int i = 0; i < ASize; i++)
        if (A[i] == 0) zeros[m++] = i;
    zeros[m++] = ASize;

    int res = 0;
    // 遍历零的位置列表，找到最大连续 1 的长度
    for (int j = K + 1; j < m; j++) {
        int v = zeros[j] - zeros[j - K - 1] - 1;
        if (v > res) res = v;
    }

    // 对应 Python 的 `res or K and len(A)`：res 非零取 res，否则 K 为 0 取 0，否则取 len(A)
    if (res == 0) {
        if (K != 0) res = ASize;
    }
    free(zeros);
    return res;
}
