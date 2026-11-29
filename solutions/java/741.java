// 741. Cherry Pickup
import java.util.*;
class Solution {
    int n;
    int[][] grid;
    int[][][][] memo;

    public int cherryPickup(int[][] grid) {
        this.grid = grid;
        n = grid.length;
        // 右下角为 -1 直接返回 0
        if (grid[n - 1][n - 1] == -1) return 0;
        // 四维记忆化 dp(i1,j1,i2,j2)
        memo = new int[n][n][n][n];
        for (int[][][] a : memo) for (int[][] b : a) for (int[] c : b) Arrays.fill(c, Integer.MIN_VALUE);
        return Math.max(0, dp(0, 0, 0, 0));
    }

    private int dp(int i1, int j1, int i2, int j2) {
        // 越界或遇到 -1
        if (i1 == n || j1 == n || i2 == n || j2 == n) return -1;
        if (grid[i1][j1] == -1 || grid[i2][j2] == -1) return -1;
        if (memo[i1][j1][i2][j2] != Integer.MIN_VALUE) return memo[i1][j1][i2][j2];
        // 同时到达终点
        if (i1 == n - 1 && i2 == n - 1 && j1 == n - 1 && j2 == n - 1)
            return grid[n - 1][n - 1];
        // 四种移动取最大
        int mx = Math.max(Math.max(dp(i1 + 1, j1, i2 + 1, j2), dp(i1 + 1, j1, i2, j2 + 1)),
                          Math.max(dp(i1, j1 + 1, i2 + 1, j2), dp(i1, j1 + 1, i2, j2 + 1)));
        int out;
        if (mx == -1) out = -1;
        else if (i1 == i2 && j1 == j2) out = mx + grid[i1][j1];   // 同格只算一次
        else out = mx + grid[i1][j1] + grid[i2][j2];
        memo[i1][j1][i2][j2] = out;
        return out;
    }
}
