// 74. Search a 2D Matrix
import java.util.*;
class Solution {
    public boolean searchMatrix(int[][] matrix, int target) {
        // 把矩阵拉直成一维有序数组做二分
        if (matrix.length == 0) return false;
        int m = matrix.length, n = matrix[0].length;
        int lo = 0, hi = m * n - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            int v = matrix[mid / n][mid % n];
            if (v == target) return true;
            else if (v < target) lo = mid + 1;
            else hi = mid - 1;
        }
        return false;
    }
}
