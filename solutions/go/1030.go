// 1030. Matrix Cells in Distance Order
package sol

// 从 (r0,c0) 做逐层 BFS，天然按曼哈顿距离不递减输出。
func allCellsDistOrder(R int, C int, r0 int, c0 int) [][]int {
	res := [][]int{}
	seen := make([][]bool, R)
	for i := range seen {
		seen[i] = make([]bool, C)
	}
	bfs := [][]int{{r0, c0}}
	seen[r0][c0] = true

	for len(bfs) > 0 {
		res = append(res, bfs...) // 当前层加入结果
		next := [][]int{}
		for _, cell := range bfs {
			i, j := cell[0], cell[1]
			dirs := [4][2]int{{i - 1, j}, {i + 1, j}, {i, j + 1}, {i, j - 1}}
			for _, d := range dirs {
				x, y := d[0], d[1]
				if x >= 0 && x < R && y >= 0 && y < C && !seen[x][y] {
					seen[x][y] = true
					next = append(next, []int{x, y})
				}
			}
		}
		bfs = next
	}
	return res
}
