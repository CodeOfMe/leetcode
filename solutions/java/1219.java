// 1219. Path with Maximum Gold
import java.util.*;
class Solution {
    int m, n;
    int[][] dp;
    boolean[][] seen;
    int[][] g;

    // dfs：在当前格 (i,j) 累计值为 value 时继续向四方向搜索
    void dfs(int i, int j, int value) {
        seen[i][j] = true;                       // 标记当前位置已访问
        dp[i][j] = Math.max(dp[i][j], value);    // 更新当前位置的最大值
        int[] dx = {-1, 1, 0, 0};
        int[] dy = {0, 0, -1, 1};
        for (int t = 0; t < 4; t++) {
            int x = i + dx[t], y = j + dy[t];
            if (x >= 0 && x < m && y >= 0 && y < n && g[x][y] > 0 && !seen[x][y]) {
                dfs(x, y, value + g[x][y]);
            }
        }
        seen[i][j] = false;                      // 回溯：移除当前节点
    }

    public int getMaximumGold(int[][] grid) {
        m = grid.length;
        n = grid[0].length;
        g = grid;
        dp = new int[m][n];
        seen = new boolean[m][n];
        // 遍历整个网格，寻找起点并进行深度优先搜索
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] != 0) dfs(i, j, grid[i][j]);
            }
        }
        int res = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                res = Math.max(res, dp[i][j]);
            }
        }
        return res;
    }
}
