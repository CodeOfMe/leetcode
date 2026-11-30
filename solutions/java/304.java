// 304. Range Sum Query 2D - Immutable
import java.util.*;

class NumMatrix {
    // 二维前缀和 sums 比原矩阵多一行一列，sumRegion O(1) 容斥求矩形和。
    private int[][] sums;

    public NumMatrix(int[][] matrix) {
        int rows = matrix.length;
        int cols = rows > 0 ? matrix[0].length : 0;
        sums = new int[rows + 1][cols + 1];
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                sums[i + 1][j + 1] = sums[i][j + 1] + sums[i + 1][j] - sums[i][j] + matrix[i][j];
            }
        }
    }

    public int sumRegion(int row1, int col1, int row2, int col2) {
        return sums[row2 + 1][col2 + 1] - sums[row2 + 1][col1]
             - sums[row1][col2 + 1] + sums[row1][col1];
    }
}
