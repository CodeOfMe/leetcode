// 832. Flipping an Image
#include "common.h"

int** flipAndInvertImage(int** A, int ASize, int* AColSize, int* returnSize, int** returnColumnSizes) {
    // 对每行：先水平翻转再逐位取反（1-x）
    int** res = (int**)malloc(sizeof(int*) * (ASize > 0 ? ASize : 1));
    int* rc = (int*)malloc(sizeof(int) * (ASize > 0 ? ASize : 1));
    for (int i = 0; i < ASize; i++) {
        int m = AColSize[i];
        res[i] = (int*)malloc(sizeof(int) * (m > 0 ? m : 1));
        for (int j = 0; j < m; j++) res[i][j] = 1 - A[i][m - 1 - j];
        rc[i] = m;
    }
    *returnSize = ASize;
    *returnColumnSizes = rc;
    return res;
}
