// 813. Largest Sum of Averages
import java.util.*;
class Solution {
    // 记忆化搜索：search(n, k) 表示把前 n 个数分成 k 组的最大平均分之和
    public double largestSumOfAverages(int[] A, int K) {
        int n = A.length;
        double[][] memo = new double[n + 1][K + 1];
        boolean[][] seen = new boolean[n + 1][K + 1];
        return search(A, n, K, memo, seen);
    }

    private double search(int[] A, int i, int k, double[][] memo, boolean[][] seen) {
        if (i < k) return 0.0;
        if (seen[i][k]) return memo[i][k];
        seen[i][k] = true;
        if (k == 1) {
            double s = 0.0;
            for (int j = 0; j < i; j++) s += A[j];
            return memo[i][k] = s / i;
        }
        double cur = 0.0, best = 0.0;
        for (int p = i - 1; p >= 1; p--) {
            cur += A[p];
            best = Math.max(best, search(A, p, k - 1, memo, seen) + cur / (i - p));
        }
        return memo[i][k] = best;
    }
}
