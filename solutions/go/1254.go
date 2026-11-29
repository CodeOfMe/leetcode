// 1254. Number of Closed Islands
package sol

// DFS 标记访问（置 -1）；触及边界则非封闭
func closedIsland(grid [][]int) int {
	m, n := len(grid), len(grid[0])
	var dfs func(i, j int) bool
	dfs = func(i, j int) bool {
		grid[i][j] = -1
		ret := true
		dx := []int{-1, 1, 0, 0}
		dy := []int{0, 0, -1, 1}
		for d := 0; d < 4; d++ {
			x, y := i+dx[d], j+dy[d]
			if x >= 0 && x < m && y >= 0 && y < n {
				if grid[x][y] == 0 {
					ret = dfs(x, y) && ret
				}
			} else {
				ret = false
			}
		}
		return ret
	}
	ans := 0
	for i := 0; i < m; i++ {
		for j := 0; j < n; j++ {
			if grid[i][j] == 0 {
				if dfs(i, j) {
					ans++
				}
			}
		}
	}
	return ans
}
