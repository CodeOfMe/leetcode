// 583. Delete Operation for Two Strings
package sol

// minDistance 计算两个字符串的最小编辑距离（只统计插入/删除）
func minDistance(word1 string, word2 string) int {
    m, n := len(word1), len(word2)
    dp := make([][]int, m+1)
    for i := range dp {
        dp[i] = make([]int, n+1)
    }

    for i := 0; i <= m; i++ {
        for j := 0; j <= n; j++ {
            if i == 0 || j == 0 {
                dp[i][j] = i + j
            } else if word1[i-1] == word2[j-1] {
                // 如果字符相同，不需要编辑操作
                dp[i][j] = dp[i-1][j-1]
            } else {
                // 计算插入或删除的最小编辑距离
                a := dp[i][j-1] + 1
                b := dp[i-1][j] + 1
                if a < b {
                    dp[i][j] = a
                } else {
                    dp[i][j] = b
                }
            }
        }
    }
    return dp[m][n]
}
