// 664. Strange Printer
import java.util.*;

class Solution {
    private int[][] memo;
    private String s;

    public int strangePrinter(String s) {
        this.s = s;
        int n = s.length();
        if (n == 0) return 0;
        memo = new int[n][n];
        for (int[] row : memo) Arrays.fill(row, -1);
        return dp(0, n - 1);
    }

    // 区间 DP 带记忆化，求打印 s[i..j] 的最少操作次数
    private int dp(int i, int j) {
        if (i > j) return 0;
        if (memo[i][j] != -1) return memo[i][j];
        int ans = dp(i + 1, j) + 1;
        for (int k = i + 1; k <= j; k++) {
            if (s.charAt(k) == s.charAt(i)) {
                ans = Math.min(ans, dp(i, k - 1) + dp(k + 1, j));
            }
        }
        return memo[i][j] = ans;
    }
}
