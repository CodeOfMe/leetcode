// 10. Regular Expression Matching
package sol

// 用 2D DP 实现 '.' 与 '*' 全串匹配：dp[i][j] 表示 s 前 i 个字符能否被 p 前 j 个匹配
func isMatch(s string, p string) bool {
    matchChar := func(sc, pc byte) bool { return pc == '.' || sc == pc }
    n, m := len(s), len(p)
    dp := make([][]bool, n+1)
    for i := range dp {
        dp[i] = make([]bool, m+1)
    }
    dp[0][0] = true
    for j := 2; j <= m; j++ {
        if p[j-1] == '*' {
            dp[0][j] = dp[0][j-2]
        }
    }
    for i := 1; i <= n; i++ {
        for j := 1; j <= m; j++ {
            if p[j-1] == '*' {
                dp[i][j] = dp[i][j-2] // '*' 匹配零个
                if matchChar(s[i-1], p[j-2]) {
                    dp[i][j] = dp[i][j] || dp[i-1][j]
                }
            } else if matchChar(s[i-1], p[j-1]) {
                dp[i][j] = dp[i-1][j-1]
            }
        }
    }
    return dp[n][m]
}
