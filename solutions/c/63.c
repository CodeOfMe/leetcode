// 63. Unique Paths II
#include "common.h"

// 带障碍网格的左上到右下路径数，dp 逐格累加
int uniquePathsWithObstacles(int** obstacleGrid, int obstacleGridSize, int* obstacleGridColSize) {
    if (obstacleGridSize == 0 || obstacleGridColSize[0] == 0) return 0;
    int m = obstacleGridSize, n = obstacleGridColSize[0];
    int** dp = (int**)malloc(sizeof(int*) * m);
    for (int i = 0; i < m; i++) {
        dp[i] = (int*)calloc(n, sizeof(int));
    }
    // 初始化起点
    dp[0][0] = (obstacleGrid[0][0] == 0) ? 1 : 0;
    // 初始化第一行
    for (int j = 1; j < n; j++)
        if (obstacleGrid[0][j] == 0) dp[0][j] = dp[0][j - 1];
    // 初始化第一列
    for (int i = 1; i < m; i++)
        if (obstacleGrid[i][0] == 0) dp[i][0] = dp[i - 1][0];
    // 填充 dp 表
    for (int i = 1; i < m; i++)
        for (int j = 1; j < n; j++)
            if (obstacleGrid[i][j] == 0) dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
    int ans = dp[m - 1][n - 1];
    for (int i = 0; i < m; i++) free(dp[i]);
    free(dp);
    return ans;
}
