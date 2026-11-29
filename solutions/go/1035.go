// 1035. Uncrossed Lines
package sol

// 等价于最长公共子序列（LCS）的二维 DP，与 Python 的 dp[i, j] 递推一致：
//
//	dp[i][j] = max(dp[i-1][j-1] + (A[i]==B[j]), dp[i-1][j], dp[i][j-1])
//
// Python 里 dp 是 defaultdict(int)，越界（含负下标）取 0，这里用多留一圈 0
// 的 (m+1)x(n+1) 表等价实现，答案是 dp[m][n]。
func maxUncrossedLines(a []int, b []int) int {
	m, n := len(a), len(b)
	dp := make([][]int, m+1)
	for i := range dp {
		dp[i] = make([]int, n+1)
	}
	for i := 0; i < m; i++ {
		for j := 0; j < n; j++ {
			match := dp[i][j]
			if a[i] == b[j] {
				match++
			}
			best := match
			if dp[i][j+1] > best { // dp[i-1][j]
				best = dp[i][j+1]
			}
			if dp[i+1][j] > best { // dp[i][j-1]
				best = dp[i+1][j]
			}
			dp[i+1][j+1] = best
		}
	}
	return dp[m][n]
}
