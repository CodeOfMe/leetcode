// 847. Shortest Path Visiting All Nodes
package sol

// 多源 BFS：状态为 (节点, 已访问节点位掩码)。从每个节点出发，
// 第一次到达掩码全 1 的步数即答案。
func shortestPathLength(graph [][]int) int {
	n := len(graph)
	finalState := (1 << n) - 1
	type item struct{ node, steps, state int }
	q := []item{}
	memo := map[[2]int]bool{}
	for i := 0; i < n; i++ {
		q = append(q, item{i, 0, 1 << i})
		memo[[2]int{1 << i, i}] = true
	}
	for len(q) > 0 {
		cur := q[0]
		q = q[1:]
		if cur.state == finalState {
			return cur.steps
		}
		for _, v := range graph[cur.node] {
			ns := cur.state | (1 << v)
			if !memo[[2]int{ns, v}] {
				memo[[2]int{ns, v}] = true
				q = append(q, item{v, cur.steps + 1, ns})
			}
		}
	}
	return 0
}
