// 807. Max Increase to Keep City Skyline
package sol

func maxIncreaseKeepingSkyline(grid [][]int) int {
	n := len(grid)
	m := len(grid[0])
	// mxI 为每行最大值，mxJ 为每列最大值
	mxI := make([]int, n)
	for i := 0; i < n; i++ {
		mx := grid[i][0]
		for j := 1; j < m; j++ {
			if grid[i][j] > mx {
				mx = grid[i][j]
			}
		}
		mxI[i] = mx
	}
	mxJ := make([]int, m)
	for i := 0; i < m; i++ {
		mxJ[i] = -1 << 60
	}
	for i := 0; i < n; i++ {
		for j := 0; j < m; j++ {
			if grid[i][j] > mxJ[j] {
				mxJ[j] = grid[i][j]
			}
		}
	}
	res := 0
	for i := 0; i < n; i++ {
		for j := 0; j < m; j++ {
			prev := grid[i][j]
			// 新高度取行、列最大值中较小者，保证天际线不变
			if mxI[i] < mxJ[j] {
				grid[i][j] = mxI[i]
			} else {
				grid[i][j] = mxJ[j]
			}
			res += grid[i][j] - prev
		}
	}
	return res
}
