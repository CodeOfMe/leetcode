// 59. Spiral Matrix II
import java.util.*;
class Solution {
    public int[][] generateMatrix(int n) {
        // 按螺旋方向填充，遇到边界或已填格子就右转
        int[][] matrix = new int[n][n];
        int num = 1, i = 0, j = 0;
        char dir = 'r';
        while (i >= 0 && i < n && j >= 0 && j < n && matrix[i][j] == 0) {
            matrix[i][j] = num++;
            if (dir == 'r') {
                if (j + 1 < n && matrix[i][j + 1] == 0) j++; else { i++; dir = 'd'; }
            } else if (dir == 'd') {
                if (i + 1 < n && matrix[i + 1][j] == 0) i++; else { j--; dir = 'l'; }
            } else if (dir == 'l') {
                if (j > 0 && matrix[i][j - 1] == 0) j--; else { i--; dir = 'u'; }
            } else {
                if (i > 0 && matrix[i - 1][j] == 0) i--; else { j++; dir = 'r'; }
            }
        }
        return matrix;
    }
}
