// 905. Sort Array By Parity
#include "common.h"

// 先放所有偶数，再放所有奇数，返回新数组。
// 注意负数取模：a % 2 != 0 即为奇数（与 Python 的 a % 2 真值一致）。
int* sortArrayByParity(int* A, int ASize, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * ASize);
    *returnSize = ASize;
    int k = 0;
    for (int i = 0; i < ASize; i++)
        if (A[i] % 2 == 0) res[k++] = A[i];   // 偶数在前
    for (int i = 0; i < ASize; i++)
        if (A[i] % 2 != 0) res[k++] = A[i];   // 奇数在后
    return res;
}
