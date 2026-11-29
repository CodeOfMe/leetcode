// 516. Longest Palindromic Subsequence
class Solution {
    // 最长回文子序列。dp[i][j] 表示 s[i..j] 内最长回文子序列长度。
    // 从后往前填表，保证 dp[i+1][j-1] 已计算。
    public int longestPalindromeSubseq(String s) {
        int n = s.length();
        int[][] dp = new int[n][n];
        for (int i = n - 1; i >= 0; i--) {
            dp[i][i] = 1;   // 单个字符本身是回文
            for (int j = i + 1; j < n; j++) {
                if (s.charAt(i) == s.charAt(j))
                    dp[i][j] = dp[i + 1][j - 1] + 2;   // 两端相等，长度 +2
                else
                    dp[i][j] = Math.max(dp[i + 1][j], dp[i][j - 1]);
            }
        }
        return dp[0][n - 1];
    }
}
