// 1035. Uncrossed Lines
import java.util.*;

class Solution {
    // 等价于最长公共子序列（LCS）的二维 DP，与 Python 的 dp[i, j] 递推一致：
    //   dp[i][j] = max(dp[i-1][j-1] + (A[i]==B[j]), dp[i-1][j], dp[i][j-1])
    // Python 用 defaultdict(int)，越界（含负下标）取 0，这里用多留一圈 0 的
    // (m+1)x(n+1) 表等价实现，答案是 dp[m][n]。
    public int maxUncrossedLines(int[] A, int[] B) {
        int m = A.length, n = B.length;
        int[][] dp = new int[m + 1][n + 1];
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int match = dp[i][j] + (A[i] == B[j] ? 1 : 0);
                int best = Math.max(match, dp[i][j + 1]);   // dp[i-1][j]
                best = Math.max(best, dp[i + 1][j]);        // dp[i][j-1]
                dp[i + 1][j + 1] = best;
            }
        }
        return dp[m][n];
    }
}
