// 802. Find Eventual Safe States
package sol

import "sort"

func eventualSafeNodes(graph [][]int) []int {
	// 用三色标记做 DFS：-1 未访问，0 在当前路径中，1 已确认安全。
	visited := make([]int, len(graph))
	for i := range visited {
		visited[i] = -1
	}
	var res []int
	var explore func(i int) bool
	explore = func(i int) bool {
		visited[i] = 0
		for _, v := range graph[i] {
			// 命中当前路径或未探索节点，说明存在环路，不是安全节点
			if visited[v] == 0 || (visited[v] == -1 && explore(v)) {
				return true
			}
		}
		visited[i] = 1
		res = append(res, i)
		return false
	}
	for i := 0; i < len(graph); i++ {
		if visited[i] == -1 {
			explore(i)
		}
	}
	sort.Ints(res)
	return res
}
