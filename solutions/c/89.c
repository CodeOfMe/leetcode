// 89. Gray Code
#include "common.h"

// 生成 n 位格雷码序列：镜像反射法，逐位把已有序列逆序后加上对应 2 的幂
int* grayCode(int n, int* returnSize) {
    int size = 1 << n;
    int* res = (int*)malloc(sizeof(int) * size);
    int len = 1;
    res[0] = 0; // 起点为 0

    for (int i = 0; i < n; i++) {
        // 对当前序列逆序，并加上当前位的 2 的幂后追加
        int add = 1 << i;
        for (int j = len - 1; j >= 0; j--)
            res[len + (len - 1 - j)] = res[j] + add;
        len *= 2;
    }

    *returnSize = size;
    return res;
}
