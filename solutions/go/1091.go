// 1091. Shortest Path in Binary Matrix
package sol

// 返回从左上角到右下角的最短路径长度（8 方向），如果无解返回 -1
func shortestPathBinaryMatrix(grid [][]int) int {
	n := len(grid)
	// 起点为障碍物直接返回 -1
	if grid[0][0] == 1 {
		return -1
	}
	if n == 1 {
		return 1 // 起点即终点
	}

	type pt struct{ i, j int }
	bfs := []pt{{0, 0}} // 初始化 BFS 队列
	cnt := 1            // 记录路径长度
	seen := map[pt]bool{{0, 0}: true} // 已访问集合

	dx := []int{-1, 1, 0, 0, -1, 1, -1, 1}
	dy := []int{0, 0, -1, 1, -1, 1, 1, -1}

	for len(bfs) > 0 {
		newq := []pt{} // 新的一轮可扩展结点列表
		for _, p := range bfs {
			for d := 0; d < 8; d++ {
				x, y := p.i+dx[d], p.j+dy[d]
				// 检查新结点的合法性
				if x >= 0 && x < n && y >= 0 && y < n && !seen[pt{x, y}] && grid[x][y] == 0 {
					// 如果到达终点，返回路径长度
					if x == n-1 && y == n-1 {
						return cnt + 1
					}
					newq = append(newq, pt{x, y})
					seen[pt{x, y}] = true // 记录已访问
				}
			}
		}
		cnt++      // 更新步数
		bfs = newq // 移动到下一轮的可扩展结点列表
	}
	return -1 // 未找到路径
}
