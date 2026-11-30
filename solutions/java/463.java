// 463. Island Perimeter
import java.util.*;
class Solution {
    int res;
    boolean[][] used;
    int m, n;
    int[][] g;

    public int islandPerimeter(int[][] grid) {
        g = grid;
        m = grid.length;
        n = grid[0].length;
        used = new boolean[m][n];
        res = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j] == 1 && !used[i][j]) dfs(i, j);
        return res;
    }

    // DFS：每块陆地先加 4，遇到相邻陆地各减 1 条共享边
    private void dfs(int i, int j) {
        used[i][j] = true;
        res += 4;
        int[] dx = {-1, 1, 0, 0};
        int[] dy = {0, 0, -1, 1};
        for (int d = 0; d < 4; d++) {
            int x = i + dx[d], y = j + dy[d];
            if (x >= 0 && x < m && y >= 0 && y < n && g[x][y] != 0) {
                res -= 1;
                if (!used[x][y]) dfs(x, y);
            }
        }
    }
}
