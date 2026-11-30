// 883. Projection Area of 3D Shapes
import java.util.*;
class Solution {
    public int projectionArea(int[][] grid) {
        int n = grid.length;
        int top = 0, front = 0, side = 0;
        // 顶视图：非零元素个数；前视图：每行最大值之和
        for (int i = 0; i < n; i++) {
            int rowmax = 0;
            for (int j = 0; j < n; j++) {
                if (grid[i][j] != 0) top++;
                rowmax = Math.max(rowmax, grid[i][j]);
            }
            front += rowmax;
        }
        // 侧视图：每列最大值之和
        for (int j = 0; j < n; j++) {
            int colmax = 0;
            for (int i = 0; i < n; i++) colmax = Math.max(colmax, grid[i][j]);
            side += colmax;
        }
        return top + front + side;
    }
}
