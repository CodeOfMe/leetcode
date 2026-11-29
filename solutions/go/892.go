// 892. Surface Area of 3D Shapes
package sol

func surfaceArea(grid [][]int) int {
	n := len(grid)
	var sm int64 = 0
	for i := 0; i < n; i++ {
		for j := 0; j < n; j++ {
			h := grid[i][j]
			if h != 0 {
				sm += int64(h*4 + 2) // 上下顶底 + 四个侧面
			}
			mini := func(a, b int) int {
				if a < b {
					return a
				}
				return b
			}
			if i > 0 {
				sm -= int64(mini(grid[i-1][j], h))
			}
			if j > 0 {
				sm -= int64(mini(grid[i][j-1], h))
			}
			if i < n-1 {
				sm -= int64(mini(grid[i+1][j], h))
			}
			if j < n-1 {
				sm -= int64(mini(grid[i][j+1], h))
			}
		}
	}
	return int(sm)
}
