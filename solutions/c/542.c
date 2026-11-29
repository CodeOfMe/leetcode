// 542. 01 Matrix
#include "common.h"

// 忠实移植 Python 的双向 BFS 等价 DP（两次扫描）。Python 用 float("inf")，这里用足够大的
// 整数 BIG（加 1 不溢出）。返回的二维数组直接复用输入 matrix（原地修改）。
#define BIG 1000000

int** updateMatrix(int** matrix, int matrixSize, int* matrixColSize, int* returnSize, int** returnColumnSizes) {
    int m = matrixSize;
    int n = (m > 0) ? matrixColSize[0] : 0;

    // 第一遍：非零设为 BIG，比较上方与左方
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (matrix[i][j] != 0) {
                matrix[i][j] = BIG;
                if (i > 0 && matrix[i - 1][j] + 1 < matrix[i][j])
                    matrix[i][j] = matrix[i - 1][j] + 1;
                if (j > 0 && matrix[i][j - 1] + 1 < matrix[i][j])
                    matrix[i][j] = matrix[i][j - 1] + 1;
            }
        }
    }
    // 第二遍：比较下方与右方
    for (int i = m - 1; i >= 0; i--) {
        for (int j = n - 1; j >= 0; j--) {
            if (matrix[i][j] != 0) {
                if (i + 1 < m && matrix[i + 1][j] + 1 < matrix[i][j])
                    matrix[i][j] = matrix[i + 1][j] + 1;
                if (j + 1 < n && matrix[i][j + 1] + 1 < matrix[i][j])
                    matrix[i][j] = matrix[i][j + 1] + 1;
            }
        }
    }
    *returnSize = m;
    *returnColumnSizes = matrixColSize;
    return matrix;
}
