// 924. Minimize Malware Spread
package sol

// 找到移除后能减少最多感染节点的初始节点；若无则返回最小的初始节点
func minMalwareSpread(graph [][]int, initial []int) int {
	n := len(graph)
	initials := make([]bool, n)
	uniq := map[int]bool{}
	for _, v := range initial {
		initials[v] = true
		uniq[v] = true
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

	// rank: 连通分量大小 -> 该分量唯一初始感染节点（首个即最小节点）
	rankSize := []int{}
	rankNode := []int{}

	for _, node := range sorted {
		seen := make([]bool, n)
		var dfs func(i int)
		dfs = func(i int) {
			seen[i] = true
			for j := 0; j < len(graph[i]); j++ {
				if graph[i][j] != 0 && !seen[j] {
					dfs(j)
				}
			}
		}
		dfs(node)
		// 检查当前节点是否是该连通分量内唯一的初始感染节点
		sz := 0
		initCount := 0
		for i := 0; i < n; i++ {
			if seen[i] {
				sz++
				if initials[i] {
					initCount++
				}
			}
		}
		if initCount == 1 {
			found := false
			for _, s := range rankSize {
				if s == sz {
					found = true
					break
				}
			}
			if !found {
				rankSize = append(rankSize, sz)
				rankNode = append(rankNode, node)
			}
		}
	}
	if len(rankSize) == 0 {
		return sorted[0] // 最小初始节点
	}
	best, bestSz := rankNode[0], rankSize[0]
	for r := 1; r < len(rankSize); r++ {
		if rankSize[r] > bestSz {
			bestSz = rankSize[r]
			best = rankNode[r]
		}
	}
	return best
}
