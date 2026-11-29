// 807. Max Increase to Keep City Skyline
import java.util.*;
class Solution {
    public int maxIncreaseKeepingSkyline(int[][] grid) {
        int n = grid.length;
        int m = grid[0].length;
        // mx_i[i] 为第 i 行的最大值，mx_j[j] 为第 j 列的最大值
        int[] mx_i = new int[n];
        for (int i = 0; i < n; i++) {
            int mx = Integer.MIN_VALUE;
            for (int j = 0; j < m; j++) mx = Math.max(mx, grid[i][j]);
            mx_i[i] = mx;
        }
        int[] mx_j = new int[m];
        Arrays.fill(mx_j, Integer.MIN_VALUE);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) mx_j[j] = Math.max(mx_j[j], grid[i][j]);
        }
        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                int prev = grid[i][j];
                // 提升后不能超过该行与该列的最大值（天际线）
                grid[i][j] = Math.min(mx_i[i], mx_j[j]);
                res += grid[i][j] - prev;
            }
        }
        return res;
    }
}
