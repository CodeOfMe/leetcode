// 48. Rotate Image
import java.util.*;
class Solution {
    public void rotate(int[][] matrix) {
        // 顺时针旋转 90 度：等价于先转置，再左右翻转每一行。
        // 原 Python: matrix[:] = [[row[i] for row in matrix[::-1]] ...]
        int n = matrix.length;
        // 转置
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                int t = matrix[i][j];
                matrix[i][j] = matrix[j][i];
                matrix[j][i] = t;
            }
        // 每行水平翻转
        for (int i = 0; i < n; i++)
            for (int a = 0, b = n - 1; a < b; a++, b--) {
                int t = matrix[i][a];
                matrix[i][a] = matrix[i][b];
                matrix[i][b] = t;
            }
    }
}
