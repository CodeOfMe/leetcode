// 797. All Paths From Source to Target
package sol

func allPathsSourceTarget(graph [][]int) [][]int {
	// 邻接表表示的图，DFS 找出所有从源点 0 到目标点 n-1 的路径。
	var res [][]int
	var dfs func(node int, path []int)
	dfs = func(node int, path []int) {
		if node == len(graph)-1 {
			// 到达目标节点，收集当前路径的副本
			cp := make([]int, len(path))
			copy(cp, path)
			res = append(res, cp)
		}
		// 对当前节点的所有邻居继续递归
		for _, nxt := range graph[node] {
			dfs(nxt, append(path, nxt))
		}
	}
	dfs(0, []int{0})
	return res
}
