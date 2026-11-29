// 1260. Shift 2D Grid
#include "common.h"

// 把网格展平成一维，整体右移 k（k 取模），再按列宽重组为二维。
int** shiftGrid(int** grid, int gridSize, int* gridColSize, int k,
               int* returnSize, int** returnColumnSizes) {
    int m = gridSize, n = gridColSize[0];
    int total = m * n;
    k %= total;

    int* chain = (int*)malloc(sizeof(int) * total);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            chain[i * n + j] = grid[i][j];

    // 右移 k：后 k 个移到前面
    int* shifted = (int*)malloc(sizeof(int) * total);
    for (int idx = 0; idx < total; idx++) {
        int src = (idx - k + total) % total;   // 等价于 chain[-k:]+chain[:-k]
        shifted[idx] = chain[src];
    }

    int** res = (int**)malloc(sizeof(int*) * m);
    for (int i = 0; i < m; i++) {
        res[i] = (int*)malloc(sizeof(int) * n);
        for (int j = 0; j < n; j++) res[i][j] = shifted[i * n + j];
    }
    *returnSize = m;
    *returnColumnSizes = (int*)malloc(sizeof(int) * m);
    for (int i = 0; i < m; i++) (*returnColumnSizes)[i] = n;

    free(chain); free(shifted);
    return res;
}
