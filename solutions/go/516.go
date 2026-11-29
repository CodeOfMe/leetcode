// 516. Longest Palindromic Subsequence
package sol

// 最长回文子序列。dp[i][j] 表示 s[i..j] 内最长回文子序列长度。
// 从后往前填表，保证 dp[i+1][j-1] 已计算。
func longestPalindromeSubseq(s string) int {
    n := len(s)
    dp := make([][]int, n)
    for i := range dp {
        dp[i] = make([]int, n)
    }
    for i := n - 1; i >= 0; i-- {
        dp[i][i] = 1 // 单个字符本身是回文
        for j := i + 1; j < n; j++ {
            if s[i] == s[j] {
                dp[i][j] = dp[i+1][j-1] + 2 // 两端相等，长度 +2
            } else {
                if dp[i+1][j] > dp[i][j-1] {
                    dp[i][j] = dp[i+1][j]
                } else {
                    dp[i][j] = dp[i][j-1]
                }
            }
        }
    }
    return dp[0][n-1]
}
