// 240. Search a 2D Matrix II
import java.util.*;
class Solution {
    public boolean searchMatrix(int[][] matrix, int target) {
        // 只要任意一行包含目标值，矩阵即包含目标值
        for (int[] row : matrix) {
            for (int v : row) {
                if (v == target) return true;
            }
        }
        return false;
    }
}
