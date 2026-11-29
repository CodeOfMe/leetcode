// 766. Toeplitz Matrix
import java.util.*;
class Solution {
    // 判断矩阵是否为托普利茨矩阵：每个元素都等于其左上方元素。
    public boolean isToeplitzMatrix(int[][] matrix) {
        int m = matrix.length, n = matrix[0].length;
        for (int i = 1; i < m; i++)
            for (int j = 1; j < n; j++)
                if (matrix[i][j] != matrix[i - 1][j - 1]) return false;
        return true;
    }
}
