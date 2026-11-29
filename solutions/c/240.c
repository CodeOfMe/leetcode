// 240. Search a 2D Matrix II
#include "common.h"

// 逐行线性查找：只要有一行包含 target 即返回 true（与 Python any() 语义一致）
bool searchMatrix(int** matrix, int matrixSize, int* matrixColSize, int target) {
    for (int i = 0; i < matrixSize; i++)
        for (int j = 0; j < matrixColSize[i]; j++)
            if (matrix[i][j] == target) return true;
    return false;
}
