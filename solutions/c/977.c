// 977. Squares of a Sorted Array
#include "common.h"

// 每个元素平方后排序，忠实还原 Python: sorted(x**2 for x in A)。
static int cmp_ll(const void* a, const void* b) {
    long long x = *(const long long*)a, y = *(const long long*)b;
    return x < y ? -1 : (x > y ? 1 : 0);
}

int* sortedSquares(int* A, int ASize, int* returnSize) {
    long long* sq = (long long*)malloc(sizeof(long long) * ASize);
    for (int i = 0; i < ASize; i++) sq[i] = (long long)A[i] * A[i];
    qsort(sq, ASize, sizeof(long long), cmp_ll);
    int* res = (int*)malloc(sizeof(int) * ASize);
    for (int i = 0; i < ASize; i++) res[i] = (int)sq[i];
    free(sq);
    *returnSize = ASize;
    return res;
}
