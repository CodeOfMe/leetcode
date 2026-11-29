// 980. Unique Paths III
import java.util.*;

class Solution {
    int m, n, visit, walks;
    int[][] g;

    // 深度优先搜索，参数为当前坐标 (i, j) 和已访问过的非障碍格子数量 visited
    void dfs(int i, int j, int visited) {
        if (g[i][j] == 2) {
            // 到达终点，检查是否所有非障碍格子都被访问过
            if (visited == visit) walks++;
            return;
        }
        int[] dx = {-1, 1, 0, 0};
        int[] dy = {0, 0, -1, 1};
        for (int d = 0; d < 4; d++) {
            int x = i + dx[d], y = j + dy[d];
            // 检查边界和障碍物
            if (x >= 0 && x < m && y >= 0 && y < n && g[x][y] != -1) {
                g[i][j]--;            // 标记当前位置为已访问，防止重复访问
                dfs(x, y, visited + 1);
                g[i][j]++;            // 还原现场
            }
        }
    }

    public int uniquePathsIII(int[][] grid) {
        g = grid;
        m = grid.length;
        n = grid[0].length;
        int obstacles = 0;
        for (int[] row : grid)
            for (int c : row)
                if (c == -1) obstacles++;
        visit = m * n - obstacles;  // 需要访问的非障碍格子数量
        walks = 0;

        // 遍历整个网格，寻找起点并进行深度优先搜索
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j] == 1) {
                    grid[i][j]--;  // 标记起点为已访问
                    dfs(i, j, 1);
                }
        return walks;
    }
}
