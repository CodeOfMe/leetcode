// 329. 矩阵中的最长递增路径
import java.util.*;

class Solution {
    private int[][] dp;
    private int m, n;
    private int[][] matrix;

    // 深度优先搜索：计算从 (i,j) 出发的最长递增路径长度
    private int dfs(int i, int j) {
        if (dp[i][j] == 0) {
            int best = 1;
            int[] dx = {-1, 1, 0, 0};
            int[] dy = {0, 0, -1, 1};
            for (int k = 0; k < 4; k++) {
                int x = i + dx[k], y = j + dy[k];
                if (x >= 0 && x < m && y >= 0 && y < n && matrix[x][y] > matrix[i][j]) {
                    best = Math.max(best, 1 + dfs(x, y));
                }
            }
            dp[i][j] = best;
        }
        return dp[i][j];
    }

    public int longestIncreasingPath(int[][] matrix) {
        if (matrix.length == 0) return 0;
        this.matrix = matrix;
        this.m = matrix.length;
        this.n = matrix[0].length;
        // dp 数组，记录每个位置的最长递增路径长度，0 表示未计算
        this.dp = new int[m][n];

        int res = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                res = Math.max(res, dfs(i, j));
        return res;
    }
}
