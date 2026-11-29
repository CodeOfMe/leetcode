// 63. Unique Paths II
import java.util.*;
class Solution {
    public int uniquePathsWithObstacles(int[][] obstacleGrid) {
        if (obstacleGrid.length == 0 || obstacleGrid[0].length == 0) return 0;
        int m = obstacleGrid.length, n = obstacleGrid[0].length;
        int[][] dp = new int[m][n];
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
        return dp[m - 1][n - 1];
    }
}
