// 1034. Coloring A Border
import java.util.*;

class Solution {
    private int m, n, tar;
    private int[][] grid;
    private int[][] out;
    private boolean[][] seen;

    private void dfs(int i, int j) {
        seen[i][j] = true;  // 记录已访问的单元格

        // 非内部点，或四邻颜色不全等于目标颜色，则为边界，先标 0 占位
        if (!(i > 0 && i < m - 1 && j > 0 && j < n - 1 &&
              grid[i - 1][j] == tar && grid[i + 1][j] == tar &&
              grid[i][j - 1] == tar && grid[i][j + 1] == tar)) {
            out[i][j] = 0;
        }

        // 遍历当前单元格的四个方向
        int[] dx = {-1, 1, 0, 0};
        int[] dy = {0, 0, -1, 1};
        for (int k = 0; k < 4; k++) {
            int x = i + dx[k], y = j + dy[k];
            if (x >= 0 && x < m && y >= 0 && y < n &&
                grid[x][y] == tar && !seen[x][y]) {
                dfs(x, y);
            }
        }
    }

    public int[][] colorBorder(int[][] grid, int r0, int c0, int color) {
        this.m = grid.length;
        this.n = grid[0].length;
        this.grid = grid;   // 原网格全程不修改，判色要用原值
        this.tar = grid[r0][c0];

        // 深拷贝原始网格用于着色
        this.out = new int[m][n];
        for (int i = 0; i < m; i++) this.out[i] = grid[i].clone();
        this.seen = new boolean[m][n];

        dfs(r0, c0);        // 从起始点进行深度优先搜索

        // 遍历更新后的矩阵，对边界单元格进行颜色填充
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (out[i][j] == 0) out[i][j] = color;

        return out;
    }
}
