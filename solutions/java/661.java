// 661. Image Smoother
import java.util.*;
class Solution {
    // 对每个像素取自身及邻域有效像素的平均值（向下取整）
    public int[][] imageSmoother(int[][] M) {
        int m = M.length, n = M[0].length;
        int[][] grid = new int[m][n];
        int[] dx = {0, -1, 1, 0, 0, -1, -1, 1, 1};
        int[] dy = {0, 0, 0, -1, 1, -1, 1, 1, -1};
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int sum = 0, cnt = 0;
                for (int t = 0; t < 9; t++) {
                    int ni = i + dx[t], nj = j + dy[t];
                    if (ni >= 0 && ni < m && nj >= 0 && nj < n) {
                        sum += M[ni][nj];
                        cnt++;
                    }
                }
                grid[i][j] = sum / cnt;
            }
        }
        return grid;
    }
}
