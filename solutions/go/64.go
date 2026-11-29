// 64. Minimum Path Sum
package sol

func minPathSum(grid [][]int) int {
	// 原地动态规划累加最小路径和
	if len(grid) == 0 {
		return 0
	}
	m, n := len(grid), len(grid[0])
	for j := 1; j < n; j++ {
		grid[0][j] += grid[0][j-1]
	}
	for i := 1; i < m; i++ {
		grid[i][0] += grid[i-1][0]
	}
	for i := 1; i < m; i++ {
		for j := 1; j < n; j++ {
			up := grid[i-1][j]
			left := grid[i][j-1]
			if up < left {
				grid[i][j] += up
			} else {
				grid[i][j] += left
			}
		}
	}
	return grid[m-1][n-1]
}
