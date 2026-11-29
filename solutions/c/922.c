// 922. Sort Array By Parity II
#include "common.h"

int* sortArrayByParityII(int* A, int ASize, int* returnSize) {
    // 分离出偶数和奇数列表
    int* even = (int*)malloc(sizeof(int) * ASize);
    int* odd = (int*)malloc(sizeof(int) * ASize);
    int ne = 0, no = 0;
    for (int i = 0; i < ASize; i++) {
        if (A[i] % 2 == 0) even[ne++] = A[i];
        else odd[no++] = A[i];
    }
    int* res = (int*)malloc(sizeof(int) * ASize);
    *returnSize = ASize;
    // 索引偶取偶数、索引奇取奇数，均从末尾弹出（对齐 Python pop()）
    for (int i = 0; i < ASize; i++) {
        if (i % 2 == 0) res[i] = even[--ne];
        else res[i] = odd[--no];
    }
    free(even); free(odd);
    return res;
}
