// 928. Minimize Malware Spread II
package sol

// dfs 返回 true 表示从 i 出发能到达的"未访问"区域内不含任何初始感染节点
// seen 是共享的访问集，对应 Python 闭包里的 seen 变量
func dfs(graph [][]int, initials []bool, seen []bool, i int) bool {
	seen[i] = true
	for j := 0; j < len(graph[i]); j++ {
		if graph[i][j] != 0 && !seen[j] {
			var cond bool
			if initials[j] {
				cond = true // j in initials
			} else {
				cond = !dfs(graph, initials, seen, j) // not dfs(j)
			}
			if cond {
				return false // any(...) 命中
			}
		}
	}
	return true
}

// 找到移除后能减少最多感染节点的初始节点
func minMalwareSpread(graph [][]int, initial []int) int {
	n := len(graph)
	initials := make([]bool, n)
	res := initial[0]
	uniq := map[int]bool{}
	for _, v := range initial {
		initials[v] = true
		uniq[v] = true
		if v < res {
			res = v
		}
	}
	sorted := []int{}
	for v := range uniq {
		sorted = append(sorted, v)
	}
	for i := 0; i < len(sorted); i++ {
		for j := i + 1; j < len(sorted); j++ {
			if sorted[j] < sorted[i] {
				sorted[i], sorted[j] = sorted[j], sorted[i]
			}
		}
	}

	mx := 1
	for _, node := range sorted {
		impact := make([]bool, n)
		impactCount := 0
		for j := 0; j < n; j++ {
			seen := make([]bool, n) // seen = {node}
			seen[node] = true
			if graph[node][j] != 0 && !initials[j] && dfs(graph, initials, seen, j) {
				for i := 0; i < n; i++ {
					if seen[i] && !impact[i] {
						impact[i] = true
						impactCount++
					}
				}
			}
		}
		if impactCount > mx {
			res = node
			mx = impactCount
		}
	}
	return res
}
