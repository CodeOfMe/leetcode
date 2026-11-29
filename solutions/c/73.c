// 73. Set Matrix Zeroes
#include "common.h"

// 用额外的行列标记数组记录需要置零的行列，再统一置零
void setZeroes(int** matrix, int matrixSize, int* matrixColSize) {
    if (matrixSize == 0) return;
    int m = matrixSize, n = matrixColSize[0];
    char* zr = (char*)calloc(m, 1);
    char* zc = (char*)calloc(n, 1);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (matrix[i][j] == 0) { zr[i] = 1; zc[j] = 1; }
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (zr[i] || zc[j]) matrix[i][j] = 0;
    free(zr); free(zc);
}
