// 304. Range Sum Query 2D - Immutable
#include "common.h"

// 二维前缀和 sums 比原矩阵多一行一列，sumRegion O(1) 容斥求矩形和。
typedef struct {
    int** sums;   // (rows+1) x (cols+1)
    int rows;
    int cols;
} NumMatrix;

NumMatrix* numMatrixCreate(int** matrix, int matrixSize, int* matrixColSize) {
    NumMatrix* obj = (NumMatrix*)malloc(sizeof(NumMatrix));
    int rows = matrixSize;
    int cols = rows ? matrixColSize[0] : 0;
    int W = cols + 1;
    int** sums = (int**)malloc(sizeof(int*) * (rows + 1));
    for (int i = 0; i <= rows; i++) {
        sums[i] = (int*)calloc(W, sizeof(int));
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            sums[i + 1][j + 1] = sums[i][j + 1] + sums[i + 1][j] - sums[i][j] + matrix[i][j];
        }
    }
    obj->sums = sums;
    obj->rows = rows;
    obj->cols = cols;
    return obj;
}

int numMatrixSumRegion(NumMatrix* obj, int row1, int col1, int row2, int col2) {
    int** s = obj->sums;
    return s[row2 + 1][col2 + 1] - s[row2 + 1][col1] - s[row1][col2 + 1] + s[row1][col1];
}

void numMatrixFree(NumMatrix* obj) {
    for (int i = 0; i <= obj->rows; i++) free(obj->sums[i]);
    free(obj->sums);
    free(obj);
}
