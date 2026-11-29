// 1039. Minimum Score Triangulation of Polygon
import java.util.*;

class Solution {
    // 区间 DP 自顶向下 + memo，对应 Python 的 memo 字典
    int[][] memo;
    int[] A;

    int dp(int i, int j) {
        if (memo[i][j] != -1) return memo[i][j];
        int best = Integer.MAX_VALUE;
        for (int k = i + 1; k < j; k++) {
            best = Math.min(best, dp(i, k) + dp(k, j) + A[i] * A[j] * A[k]);
        }
        if (best == Integer.MAX_VALUE) best = 0; // 无可分割点时为 0
        return memo[i][j] = best;
    }

    public int minScoreTriangulation(int[] A) {
        int n = A.length;
        this.A = A;
        this.memo = new int[n][n];
        for (int[] row : memo) Arrays.fill(row, -1);
        return dp(0, n - 1);
    }
}
