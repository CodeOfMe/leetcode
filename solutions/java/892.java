// 892. Surface Area of 3D Shapes
import java.util.*;
class Solution {
    public int surfaceArea(int[][] grid) {
        int n = grid.length; long sm = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                int h = grid[i][j];
                if (h != 0) sm += h * 4 + 2;      // 上下顶底 + 四个侧面
                if (i > 0)     sm -= Math.min(grid[i - 1][j], h);
                if (j > 0)     sm -= Math.min(grid[i][j - 1], h);
                if (i < n - 1) sm -= Math.min(grid[i + 1][j], h);
                if (j < n - 1) sm -= Math.min(grid[i][j + 1], h);
            }
        return (int) sm;
    }
}
