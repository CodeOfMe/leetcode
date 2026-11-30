// 54. Spiral Matrix
import java.util.*;
class Solution {
    private int m, n;
    private int[][] mat;
    private boolean[][] seen;
    private List<Integer> res;

    // 递归 DFS 模拟螺旋遍历，seen 记录已访问格子
    private void dfs(int i, int j, char d) {
        seen[i][j] = true;
        res.add(mat[i][j]);

        if (d == 'r') { // 右
            if (j + 1 < n && !seen[i][j + 1]) dfs(i, j + 1, d);
            else if (i + 1 < m && !seen[i + 1][j]) dfs(i + 1, j, 'd'); // 下
        } else if (d == 'd') { // 下
            if (i + 1 < m && !seen[i + 1][j]) dfs(i + 1, j, d);
            else if (j - 1 >= 0 && !seen[i][j - 1]) dfs(i, j - 1, 'l'); // 左
        } else if (d == 'l') { // 左
            if (j - 1 >= 0 && !seen[i][j - 1]) dfs(i, j - 1, d);
            else if (i - 1 >= 0 && !seen[i - 1][j]) dfs(i - 1, j, 'u'); // 上
        } else { // 上
            if (i - 1 >= 0 && !seen[i - 1][j]) dfs(i - 1, j, d);
            else if (j + 1 < n && !seen[i][j + 1]) dfs(i, j + 1, 'r');
        }
    }

    public List<Integer> spiralOrder(int[][] matrix) {
        res = new ArrayList<>();
        if (matrix.length == 0) return res;
        m = matrix.length; n = matrix[0].length; mat = matrix;
        seen = new boolean[m][n];
        dfs(0, 0, 'r'); // 从 (0,0) 开始，初始方向为右
        return res;
    }
}
