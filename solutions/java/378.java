// 378. Kth Smallest Element in a Sorted Matrix
import java.util.*;
class Solution {
    // 忠实还原 Python：展平成一维，排序后取第 k-1 个元素
    public int kthSmallest(int[][] matrix, int k) {
        int m = matrix.length, n = matrix[0].length;
        int[] flat = new int[m * n];
        int idx = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) flat[idx++] = matrix[i][j];
        Arrays.sort(flat);
        return flat[k - 1];
    }
}
