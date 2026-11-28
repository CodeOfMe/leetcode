// 378. Kth Smallest Element in a Sorted Matrix
#include "common.h"

static int cmp_int(const void* a, const void* b) {
    return (*(const int*)a) - (*(const int*)b);
}

// 忠实还原 Python：把矩阵展平成一维，排序后取第 k-1 个元素
int kthSmallest(int** matrix, int matrixSize, int* matrixColSize, int k) {
    int n = matrixColSize[0];
    int total = matrixSize * n;
    int* flat = (int*)malloc(sizeof(int) * total);
    int idx = 0;
    for (int i = 0; i < matrixSize; i++)
        for (int j = 0; j < n; j++) flat[idx++] = matrix[i][j];
    qsort(flat, total, sizeof(int), cmp_int);
    int ans = flat[k - 1];
    free(flat);
    return ans;
}
