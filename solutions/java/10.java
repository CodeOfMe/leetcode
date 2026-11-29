// 10. Regular Expression Matching
import java.util.*;
class Solution {
    // 用 2D DP 实现 '.' 与 '*' 全串匹配（dp[i][j]: s 前 i 个能否被 p 前 j 个匹配）
    private boolean matchChar(char sc, char pc) {
        return pc == '.' || sc == pc;
    }
    public boolean isMatch(String s, String p) {
        int n = s.length(), m = p.length();
        boolean[][] dp = new boolean[n + 1][m + 1];
        dp[0][0] = true;
        for (int j = 2; j <= m; j++)
            if (p.charAt(j - 1) == '*') dp[0][j] = dp[0][j - 2];
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (p.charAt(j - 1) == '*') {
                    dp[i][j] = dp[i][j - 2]; // '*' 匹配零个
                    if (matchChar(s.charAt(i - 1), p.charAt(j - 2)))
                        dp[i][j] = dp[i][j] || dp[i - 1][j];
                } else if (matchChar(s.charAt(i - 1), p.charAt(j - 1))) {
                    dp[i][j] = dp[i - 1][j - 1];
                }
            }
        }
        return dp[n][m];
    }
}
