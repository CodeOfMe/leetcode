// 684. Redundant Connection
package sol

func findRedundantConnection(edges [][]int) []int {
	parent := make([]int, len(edges)+1)
	var find func(int) int
	find = func(x int) int {
		if parent[x] == 0 {
			return x
		}
		parent[x] = find(parent[x]) // 路径压缩
		return parent[x]
	}
	res := []int{0, 0}
	for _, e := range edges {
		x, y := e[0], e[1]
		rx, ry := find(x-1), find(y-1)
		if rx != ry {
			parent[rx] = ry // 合并两个集合
		} else {
			res = []int{x, y} // 合并失败即冗余边
		}
	}
	return res
}
