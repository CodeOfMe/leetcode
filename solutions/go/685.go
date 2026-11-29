// 685. Redundant Connection II
package sol

func findRedundantDirectedConnection(edges [][]int) []int {
	n := len(edges)
	par := make([]int, n+1)
	var root func(int) int
	root = func(i int) int {
		if par[i] == i {
			return i
		}
		return root(par[i])
	}
	// a==0 代表 Python 中的 None
	a, b, c := 0, 0, 0
	for i, edge := range edges {
		if par[edge[1]] != 0 {
			a, b, c = par[edge[1]], edge[0], edge[1]
			edges[i][0] = 0 // 把重复边起点置 0
		} else {
			par[edge[1]] = edge[0]
		}
	}
	for i := 0; i <= n; i++ {
		par[i] = i
	}
	for _, e := range edges {
		u, v := e[0], e[1]
		if u != 0 {
			if root(u) == v {
				if a != 0 {
					return []int{a, c}
				}
				return []int{u, v}
			}
			par[v] = u
		}
	}
	return []int{b, c}
}
