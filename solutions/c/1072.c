// 1072. Flip Columns For Maximum Number of Equal Rows
#include "common.h"

// 计算在矩阵中通过翻转列操作可以使得相同的最大行数
int maxEqualRowsAfterFlips(int** matrix, int matrixSize, int* matrixColSize) {
    int n = matrixColSize[0];
    int res = 0;
    // 遍历每一行
    for (int r = 0; r < matrixSize; r++) {
        // 获取当前行的反向序列
        int* inv = (int*)malloc(sizeof(int) * n);
        for (int c = 0; c < n; c++) inv[c] = 1 - matrix[r][c];

        // 检查当前行及其反转行在矩阵中出现的次数，并更新最大值
        int cnt = 0;
        for (int k = 0; k < matrixSize; k++) {
            bool same = true, invSame = true;
            for (int c = 0; c < n; c++) {
                if (matrix[k][c] != matrix[r][c]) same = false;
                if (matrix[k][c] != inv[c]) invSame = false;
                if (!same && !invSame) break;
            }
            if (same || invSame) cnt++;
        }
        if (cnt > res) res = cnt;
        free(inv);
    }
    return res;
}
