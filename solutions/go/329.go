// 329. 矩阵中的最长递增路径
package sol

// longestIncreasingPath 计算矩阵中最长严格递增路径长度
func longestIncreasingPath(matrix [][]int) int {
	if len(matrix) == 0 {
		return 0
	}
	m, n := len(matrix), len(matrix[0])
	// dp 数组，记录每个位置的最长递增路径长度，0 表示未计算
	dp := make([][]int, m)
	for i := range dp {
		dp[i] = make([]int, n)
	}

	var dfs func(i, j int) int
	dfs = func(i, j int) int {
		if dp[i][j] == 0 {
			best := 1
			dirs := [4][2]int{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}
			for _, d := range dirs {
				x, y := i+d[0], j+d[1]
				if x >= 0 && x < m && y >= 0 && y < n && matrix[x][y] > matrix[i][j] {
					if cand := 1 + dfs(x, y); cand > best {
						best = cand
					}
				}
			}
			dp[i][j] = best
		}
		return dp[i][j]
	}

	res := 0
	for i := 0; i < m; i++ {
		for j := 0; j < n; j++ {
			if v := dfs(i, j); v > res {
				res = v
			}
		}
	}
	return res
}
