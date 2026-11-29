// 64. Minimum Path Sum
#include "common.h"

// 原地动态规划累加最小路径和
int minPathSum(int** grid, int gridSize, int* gridColSize) {
    if (gridSize == 0) return 0;
    int m = gridSize, n = gridColSize[0];
    for (int j = 1; j < n; j++) grid[0][j] += grid[0][j - 1];
    for (int i = 1; i < m; i++) grid[i][0] += grid[i - 1][0];
    for (int i = 1; i < m; i++)
        for (int j = 1; j < n; j++) {
            int up = grid[i - 1][j], left = grid[i][j - 1];
            grid[i][j] += (up < left ? up : left);
        }
    return grid[m - 1][n - 1];
}
