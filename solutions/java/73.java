// 73. Set Matrix Zeroes
import java.util.*;
class Solution {
    public void setZeroes(int[][] matrix) {
        // 记录含 0 的行与列，再统一置零
        int m = matrix.length, n = matrix[0].length;
        boolean[] zr = new boolean[m], zc = new boolean[n];
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (matrix[i][j] == 0) { zr[i] = true; zc[j] = true; }
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (zr[i] || zc[j]) matrix[i][j] = 0;
    }
}
