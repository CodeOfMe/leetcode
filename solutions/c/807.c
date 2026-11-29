// 807. Max Increase to Keep City Skyline
#include "common.h"

// 每行最大 mx_i、每列最大 mx_j；每个格子最多提升到 min(mx_i,mx_j)，累计增量。
int maxIncreaseKeepingSkyline(int** grid, int gridSize, int* gridColSize) {
    int n = gridSize, m = gridColSize[0];
    int* mx_i = (int*)malloc(sizeof(int) * n);
    int* mx_j = (int*)malloc(sizeof(int) * m);
    for (int i = 0; i < n; i++) {
        int mx = grid[i][0];
        for (int j = 1; j < m; j++) if (grid[i][j] > mx) mx = grid[i][j];
        mx_i[i] = mx;
    }
    for (int j = 0; j < m; j++) {
        int mx = grid[0][j];
        for (int i = 1; i < n; i++) if (grid[i][j] > mx) mx = grid[i][j];
        mx_j[j] = mx;
    }
    int res = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int prev = grid[i][j];
            int lim = mx_i[i] < mx_j[j] ? mx_i[i] : mx_j[j];
            grid[i][j] = lim;
            res += grid[i][j] - prev;
        }
    }
    free(mx_i); free(mx_j);
    return res;
}
