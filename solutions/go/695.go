// 695. Max Area of Island
package sol

// explore 递归探索陆地并置 0 标记已访问，返回当前岛屿面积
func explore695(grid [][]int, i, j int) int {
	grid[i][j] = 0
	area := 1
	dx := []int{-1, 1, 0, 0}
	dy := []int{0, 0, -1, 1}
	for d := 0; d < 4; d++ {
		x, y := i+dx[d], j+dy[d]
		if x >= 0 && x < len(grid) && y >= 0 && y < len(grid[0]) && grid[x][y] == 1 {
			area += explore695(grid, x, y)
		}
	}
	return area
}

func maxAreaOfIsland(grid [][]int) int {
	best := 0
	for i := range grid {
		for j := range grid[i] {
			if grid[i][j] == 1 {
				a := explore695(grid, i, j)
				if a > best {
					best = a
				}
			}
		}
	}
	return best
}
