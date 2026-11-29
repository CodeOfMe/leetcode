// 803. Bricks Falling When Hit
package sol

func hitBricks(grid [][]int, hits [][]int) []int {
	m, n := len(grid), len(grid[0])
	ret := make([]int, len(hits))

	// dfs 从 (i,j) 出发把相连砖块标记为 2，返回连通块大小。
	var dfs func(i, j int) int
	dfs = func(i, j int) int {
		if !(0 <= i && i < m && 0 <= j && j < n) || grid[i][j] != 1 {
			return 0
		}
		grid[i][j] = 2
		return 1 + dfs(i-1, j) + dfs(i+1, j) + dfs(i, j-1) + dfs(i, j+1)
	}

	// isConnected 判断 (i,j) 是否与顶部或已稳定的砖块相连。
	isConnected := func(i, j int) bool {
		if i == 0 {
			return true
		}
		for _, off := range [4][2]int{{-1, 0}, {1, 0}, {0, -1}, {0, 1}} {
			x, y := i+off[0], j+off[1]
			if x >= 0 && x < m && y >= 0 && y < n && grid[x][y] == 2 {
				return true
			}
		}
		return false
	}

	// 先把所有命中位置的砖去掉
	for _, h := range hits {
		grid[h[0]][h[1]] -= 1
	}
	// 求所有命中之后仍稳定的连通块
	for i := 0; i < n; i++ {
		dfs(0, i)
	}
	// 逆序把砖加回来，统计每次新稳定下来的砖数
	for k := len(hits) - 1; k >= 0; k-- {
		i, j := hits[k][0], hits[k][1]
		grid[i][j] += 1
		if grid[i][j] == 1 && isConnected(i, j) {
			ret[k] = dfs(i, j) - 1
		}
	}
	return ret
}
