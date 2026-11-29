// 1260. Shift 2D Grid
import java.util.*;
class Solution {
    // 展平成一维，整体右移 k（取模），再按列宽重组
    public List<List<Integer>> shiftGrid(int[][] grid, int k) {
        int m = grid.length, n = grid[0].length, total = m * n;
        k %= total;
        int[] chain = new int[total];
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) chain[i * n + j] = grid[i][j];
        List<List<Integer>> res = new ArrayList<>();
        for (int i = 0; i < m; i++) {
            List<Integer> row = new ArrayList<>();
            for (int j = 0; j < n; j++) {
                int idx = i * n + j;
                row.add(chain[(idx - k + total) % total]);
            }
            res.add(row);
        }
        return res;
    }
}
