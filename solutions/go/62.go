// 62. Unique Paths
package sol

func uniquePaths(m int, n int) int {
	// dp[i][j] 表示到 (i,j) 的路径数；m 列数，n 行数
	dp := make([][]int, n)
	for i := range dp {
		dp[i] = make([]int, m)
	}
	dp[0][0] = 1 // 起始点路径数为 1
	for i := 0; i < n; i++ {
		for j := 0; j < m; j++ {
			if i-1 >= 0 {
				dp[i][j] += dp[i-1][j]
			}
			if j-1 >= 0 {
				dp[i][j] += dp[i][j-1]
			}
		}
	}
	return dp[n-1][m-1]
}
