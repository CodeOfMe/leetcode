// 1238. Circular Permutation in Binary Representation
#include "common.h"

// 通过格雷码公式 i ^ (i >> 1) 再与 start 异或，得到从 start 开始的循环排列
int* circularPermutation(int n, int start, int* returnSize) {
    int size = 1 << n;
    int* res = (int*)malloc(sizeof(int) * size);
    for (int i = 0; i < size; i++) {
        res[i] = start ^ i ^ (i >> 1);
    }
    *returnSize = size;
    return res;
}
