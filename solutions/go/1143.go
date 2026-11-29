// 1143. Longest Common Subsequence
package sol

func longestCommonSubsequence(a string, b string) int {
    m, n := len(a), len(b)
    // dp[i][j]: a 前 i 个与 b 前 j 个的最长公共子序列长度
    dp := make([][]int, m+1)
    for i := range dp {
        dp[i] = make([]int, n+1)
    }
    for i := 1; i <= m; i++ {
        for j := 1; j <= n; j++ {
            if a[i-1] == b[j-1] {
                dp[i][j] = dp[i-1][j-1] + 1
            } else {
                if dp[i][j-1] > dp[i-1][j] {
                    dp[i][j] = dp[i][j-1]
                } else {
                    dp[i][j] = dp[i-1][j]
                }
            }
        }
    }
    return dp[m][n]
}
