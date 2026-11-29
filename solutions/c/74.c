// 74. Search a 2D Matrix
#include "common.h"

// 把二维矩阵看作一行有序数组，整体二分
bool searchMatrix(int** matrix, int matrixSize, int* matrixColSize, int target) {
    if (matrixSize == 0) return false;
    int m = matrixSize, n = matrixColSize[0];
    int lo = 0, hi = m * n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int v = matrix[mid / n][mid % n];
        if (v == target) return true;
        else if (v < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return false;
}
