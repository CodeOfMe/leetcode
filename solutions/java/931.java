// 931. Minimum Falling Path Sum
import java.util.*;
class Solution {
    // 自第二行起，每个元素累加上一行相邻三格的最小值，最后取末行最小
    public int minFallingPathSum(int[][] A) {
        int n = A.length;
        for (int i = 1; i < n; i++)
            for (int j = 0; j < n; j++) {
                int lo = Math.max(0, j - 1);
                int hi = Math.min(j + 1, n - 1);   // 上一行 [lo, hi] 的最小值
                int mn = A[i - 1][j];
                for (int k = lo; k <= hi; k++) mn = Math.min(mn, A[i - 1][k]);
                A[i][j] += mn;
            }
        int res = A[n - 1][0];
        for (int j = 1; j < n; j++) res = Math.min(res, A[n - 1][j]);
        return res;
    }
}
