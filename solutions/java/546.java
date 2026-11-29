// 546. Remove Boxes
import java.util.*;
class Solution {
    // 忠实移植 Python 的三维记忆化 DP。memo 大小 n^3（LeetCode 约束 n<=100）。
    int[] A;
    int n;
    int[][][] memo;
    boolean[][][] done;

    int dp(int i, int j, int k) {
        if (i > j) return 0;
        if (done[i][j][k]) return memo[i][j][k];
        int i0 = i;                              // 原始 i（memo 以原始 i,j,k 为键）
        int m = i;
        while (m + 1 <= j && A[m + 1] == A[i]) m++;   // 合并 A[i] 的连续段进 k
        i = m;
        k = k + m - i0;
        int ans = dp(i + 1, j, 0) + (k + 1) * (k + 1);
        for (int m2 = i + 1; m2 <= j; m2++) {
            if (A[i] == A[m2])
                ans = Math.max(ans, dp(i + 1, m2 - 1, 0) + dp(m2, j, k + 1));
        }
        done[i][j][k] = true;
        memo[i][j][k] = ans;
        return ans;
    }

    public int removeBoxes(int[] boxes) {
        A = boxes;
        n = boxes.length;
        if (n == 0) return 0;
        memo = new int[n][n][n];
        done = new boolean[n][n][n];
        return dp(0, n - 1, 0);
    }
}
