// 985. Sum of Even Numbers After Queries
#include "common.h"

int* sumEvenAfterQueries(int* A, int ASize, int** queries, int queriesSize,
                         int* queriesColSize, int* returnSize) {
    // 初始偶数和
    int even_sum = 0;
    for (int i = 0; i < ASize; i++)
        if (A[i] % 2 == 0) even_sum += A[i];
    int* res = (int*)malloc(sizeof(int) * queriesSize);
    for (int i = 0; i < queriesSize; i++) {
        int val = queries[i][0], ind = queries[i][1];
        (void)queriesColSize;
        if (A[ind] % 2 == 0) even_sum -= A[ind];  // 先减去旧值
        A[ind] += val;
        if (A[ind] % 2 == 0) even_sum += A[ind];  // 再加上新值
        res[i] = even_sum;
    }
    *returnSize = queriesSize;
    return res;
}
