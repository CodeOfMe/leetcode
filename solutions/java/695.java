// 695. Max Area of Island
import java.util.*;
class Solution {
    int[][] g;
    int m, n;

    // 递归探索陆地并置 0 标记已访问，返回当前岛屿面积
    int explore(int i, int j) {
        g[i][j] = 0;
        int area = 1;
        int[] dx = {-1, 1, 0, 0};
        int[] dy = {0, 0, -1, 1};
        for (int d = 0; d < 4; d++) {
            int x = i + dx[d], y = j + dy[d];
            if (x >= 0 && x < m && y >= 0 && y < n && g[x][y] == 1)
                area += explore(x, y);
        }
        return area;
    }

    public int maxAreaOfIsland(int[][] grid) {
        g = grid;
        m = grid.length;
        n = m > 0 ? grid[0].length : 0;
        int best = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j] == 1)
                    best = Math.max(best, explore(i, j));
        return best;
    }
}
