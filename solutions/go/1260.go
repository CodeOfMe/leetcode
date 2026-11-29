// 1260. Shift 2D Grid
package sol

// 展平成一维，整体右移 k（取模），再按列宽重组
func shiftGrid(grid [][]int, k int) [][]int {
	m, n := len(grid), len(grid[0])
	total := m * n
	k %= total
	chain := make([]int, total)
	for i := 0; i < m; i++ {
		for j := 0; j < n; j++ {
			chain[i*n+j] = grid[i][j]
		}
	}
	shifted := make([]int, total)
	for idx := 0; idx < total; idx++ {
		shifted[idx] = chain[(idx-k+total)%total]
	}
	res := make([][]int, m)
	for i := 0; i < m; i++ {
		res[i] = make([]int, n)
		for j := 0; j < n; j++ {
			res[i][j] = shifted[i*n+j]
		}
	}
	return res
}
