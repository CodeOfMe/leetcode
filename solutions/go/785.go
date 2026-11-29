// 785. Is Graph Bipartite?
package sol

// 深度优先搜索：给邻接点分配相反的"侧"，若发现同侧冲突返回 false
func dfs(node int, side []int, graph [][]int) bool {
	for _, v := range graph[node] {
		if side[v] == 0 {
			side[v] = -side[node]
			if !dfs(v, side, graph) {
				return false
			}
		} else if side[v] == side[node] {
			return false
		}
	}
	return true
}

// 判断图是否为二分图
func isBipartite(graph [][]int) bool {
	side := make([]int, len(graph)) // 0 表示未访问
	for i := 0; i < len(graph); i++ {
		if side[i] == 0 {
			side[i] = 1
		}
		if !dfs(i, side, graph) {
			return false
		}
	}
	return true
}
