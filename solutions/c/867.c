// 867. Transpose Matrix
#include "common.h"

// 矩阵转置：输出 b[j][i] = A[i][j]，行数 = A 的列数，列数 = A 的行数
int** transpose(int** A, int ASize, int* AColSize, int* returnSize, int** returnColumnSizes) {
    int m = ASize, n = AColSize[0];
    int** out = (int**)malloc(sizeof(int*) * n);
    *returnColumnSizes = (int*)malloc(sizeof(int) * n);
    for (int j = 0; j < n; j++) {
        out[j] = (int*)malloc(sizeof(int) * m);
        for (int i = 0; i < m; i++) out[j][i] = A[i][j];
        (*returnColumnSizes)[j] = m;
    }
    *returnSize = n;
    return out;
}
