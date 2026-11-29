// 1252. Cells with Odd Values in a Matrix
#include "common.h"

// 统计每行、每列被 increment 的次数；格子 (i,j) 被改 row[i]+col[j] 次，奇数即计数。
int oddCells(int n, int m, int** indices, int indicesSize, int* indicesColSize) {
    int* row = (int*)calloc(n, sizeof(int));
    int* col = (int*)calloc(m, sizeof(int));
    for (int t = 0; t < indicesSize; t++) {
        row[indices[t][0]]++;
        col[indices[t][1]]++;
    }
    int ans = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            ans += (row[i] + col[j]) % 2;
    free(row); free(col);
    return ans;
}
