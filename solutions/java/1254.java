// 1254. Number of Closed Islands
import java.util.*;
class Solution {
    // DFS 标记访问（置 -1）；触及边界则非封闭
    private boolean dfs(int[][] grid, int m, int n, int i, int j) {
        grid[i][j] = -1;
        boolean ret = true;
        int[] dx = {-1, 1, 0, 0}, dy = {0, 0, -1, 1};
        for (int d = 0; d < 4; d++) {
            int x = i + dx[d], y = j + dy[d];
            if (x >= 0 && x < m && y >= 0 && y < n) {
                if (grid[x][y] == 0) ret = dfs(grid, m, n, x, y) && ret;
            } else ret = false;
        }
        return ret;
    }
    public int closedIsland(int[][] grid) {
        int m = grid.length, n = grid[0].length, ans = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j] == 0 && dfs(grid, m, n, i, j)) ans++;
        return ans;
    }
}
