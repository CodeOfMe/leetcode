// 1034. Coloring A Border
package sol

func colorBorder(grid [][]int, r0 int, c0 int, color int) [][]int {
	m, n := len(grid), len(grid[0])
	tar := grid[r0][c0] // 目标颜色

	// 深拷贝原始网格用于着色（原网格不修改，判色要用原值）
	out := make([][]int, m)
	for i := range grid {
		out[i] = make([]int, n)
		copy(out[i], grid[i])
	}

	seen := make([][]bool, m)
	for i := range seen {
		seen[i] = make([]bool, n)
	}

	dirs := [4][2]int{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}
	var dfs func(i, j int)
	dfs = func(i, j int) {
		seen[i][j] = true // 记录已访问的单元格

		// 非内部点，或四邻颜色不全等于目标颜色，则为边界，先标 0 占位
		if !(i > 0 && i < m-1 && j > 0 && j < n-1 &&
			grid[i-1][j] == tar && grid[i+1][j] == tar &&
			grid[i][j-1] == tar && grid[i][j+1] == tar) {
			out[i][j] = 0
		}

		// 遍历当前单元格的四个方向
		for _, d := range dirs {
			x, y := i+d[0], j+d[1]
			if x >= 0 && x < m && y >= 0 && y < n &&
				grid[x][y] == tar && !seen[x][y] {
				dfs(x, y)
			}
		}
	}
	dfs(r0, c0) // 从起始点进行深度优先搜索

	// 遍历更新后的矩阵，对边界单元格进行颜色填充
	for i := 0; i < m; i++ {
		for j := 0; j < n; j++ {
			if out[i][j] == 0 {
				out[i][j] = color
			}
		}
	}
	return out
}
